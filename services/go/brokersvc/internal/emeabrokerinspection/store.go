// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerInspectionByInspectionNo returns every emea broker inspection matching the inspection no.
func (s *Store) FindEmeaBrokerInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaBrokerInspection, error) {
	const q = `SELECT inspection_no, broker_ref, insured_name, quantity, effective_date, gross_weight_kg
		FROM qnm.emea_broker_inspection WHERE inspection_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInspection
	for rows.Next() {
		var r EmeaBrokerInspection
		if err := rows.Scan(&r.InspectionNo, &r.BrokerRef, &r.InsuredName, &r.Quantity, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerInspectionByInspectionNo2 returns every emea broker inspection matching the inspection no.
func (s *Store) FindEmeaBrokerInspectionByInspectionNo2(ctx context.Context, inspectionNo string) ([]EmeaBrokerInspection, error) {
	const q = `SELECT inspection_no, broker_ref, insured_name, quantity, effective_date, gross_weight_kg
		FROM qnm.emea_broker_inspection WHERE inspection_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInspectionByInspectionNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInspection
	for rows.Next() {
		var r EmeaBrokerInspection
		if err := rows.Scan(&r.InspectionNo, &r.BrokerRef, &r.InsuredName, &r.Quantity, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerInspectionWithinAppetite5 approves emea broker inspection for the nightly close.
func IsEmeaBrokerInspectionWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerInspectionWithinAuthority allocates emea broker inspection after the broker amends the slip.
func IsEmeaBrokerInspectionWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaBrokerInspectionWithinTolerance2 approves emea broker inspection when the surveyor report arrives.
func IsEmeaBrokerInspectionWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

