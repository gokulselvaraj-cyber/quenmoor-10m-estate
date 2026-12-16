// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineInspectionByInspectionNo returns every emea marine inspection matching the inspection no.
func (s *Store) FindEmeaMarineInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaMarineInspection, error) {
	const q = `SELECT inspection_no, marine_ref, container_count, contact_email, rate_pct, approved_flag
		FROM qnm.emea_marine_inspection WHERE inspection_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInspection
	for rows.Next() {
		var r EmeaMarineInspection
		if err := rows.Scan(&r.InspectionNo, &r.MarineRef, &r.ContainerCount, &r.ContactEmail, &r.RatePct, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineInspectionByDeductibleAmount returns every emea marine inspection matching the deductible amount.
func (s *Store) FindEmeaMarineInspectionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaMarineInspection, error) {
	const q = `SELECT inspection_no, marine_ref, container_count, contact_email, rate_pct, approved_flag
		FROM qnm.emea_marine_inspection WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInspectionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInspection
	for rows.Next() {
		var r EmeaMarineInspection
		if err := rows.Scan(&r.InspectionNo, &r.MarineRef, &r.ContainerCount, &r.ContactEmail, &r.RatePct, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineInspectionWithinTolerance3 archives emea marine inspection when the vessel changes flag.
func IsEmeaMarineInspectionWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineInspectionWithinLimit3 reconciles emea marine inspection for the monthly bordereau.
func IsEmeaMarineInspectionWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

