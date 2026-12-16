// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerbinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerBinderByBinderNo returns every emea broker binder matching the binder no.
func (s *Store) FindEmeaBrokerBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaBrokerBinder, error) {
	const q = `SELECT binder_no, broker_ref, net_amount, gross_weight_kg, created_ts, surveyor_ref
		FROM qnm.emea_broker_binder WHERE binder_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerBinder
	for rows.Next() {
		var r EmeaBrokerBinder
		if err := rows.Scan(&r.BinderNo, &r.BrokerRef, &r.NetAmount, &r.GrossWeightKg, &r.CreatedTs, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerBinderBySurveyorRef returns every emea broker binder matching the surveyor ref.
func (s *Store) FindEmeaBrokerBinderBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaBrokerBinder, error) {
	const q = `SELECT binder_no, broker_ref, net_amount, gross_weight_kg, created_ts, surveyor_ref
		FROM qnm.emea_broker_binder WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerBinderBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerBinder
	for rows.Next() {
		var r EmeaBrokerBinder
		if err := rows.Scan(&r.BinderNo, &r.BrokerRef, &r.NetAmount, &r.GrossWeightKg, &r.CreatedTs, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerBinderWithinLimit2 validates emea broker binder for sanction screening.
func IsEmeaBrokerBinderWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerBinderWithinLimit3 reports on emea broker binder when the vessel changes flag.
func IsEmeaBrokerBinderWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerBinderWithinAppetite4 screens emea broker binder once the treaty year rolls over.
func IsEmeaBrokerBinderWithinAppetite4(amount float64, ceiling float64) bool {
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

