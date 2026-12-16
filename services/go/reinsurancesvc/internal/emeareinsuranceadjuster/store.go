// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceAdjusterByAdjusterNo returns every emea reinsurance adjuster matching the adjuster no.
func (s *Store) FindEmeaReinsuranceAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaReinsuranceAdjuster, error) {
	const q = `SELECT adjuster_no, reinsurance_ref, rate_pct, tax_amount, quantity, priority
		FROM qnm.emea_reinsurance_adjuster WHERE adjuster_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAdjuster
	for rows.Next() {
		var r EmeaReinsuranceAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ReinsuranceRef, &r.RatePct, &r.TaxAmount, &r.Quantity, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceAdjusterBySurveyorRef returns every emea reinsurance adjuster matching the surveyor ref.
func (s *Store) FindEmeaReinsuranceAdjusterBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaReinsuranceAdjuster, error) {
	const q = `SELECT adjuster_no, reinsurance_ref, rate_pct, tax_amount, quantity, priority
		FROM qnm.emea_reinsurance_adjuster WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAdjusterBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAdjuster
	for rows.Next() {
		var r EmeaReinsuranceAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ReinsuranceRef, &r.RatePct, &r.TaxAmount, &r.Quantity, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceAdjusterBySurveyorRef2 returns every emea reinsurance adjuster matching the surveyor ref.
func (s *Store) FindEmeaReinsuranceAdjusterBySurveyorRef2(ctx context.Context, surveyorRef string) ([]EmeaReinsuranceAdjuster, error) {
	const q = `SELECT adjuster_no, reinsurance_ref, rate_pct, tax_amount, quantity, priority
		FROM qnm.emea_reinsurance_adjuster WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAdjusterBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAdjuster
	for rows.Next() {
		var r EmeaReinsuranceAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ReinsuranceRef, &r.RatePct, &r.TaxAmount, &r.Quantity, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceAdjusterWithinTolerance4 re-rates emea reinsurance adjuster for the nightly close.
func IsEmeaReinsuranceAdjusterWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

