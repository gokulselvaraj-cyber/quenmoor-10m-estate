// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullsurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullSurveyorBySurveyorNo returns every emea hull surveyor matching the surveyor no.
func (s *Store) FindEmeaHullSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaHullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, gross_weight_kg, insured_name, created_ts, approved_flag
		FROM qnm.emea_hull_surveyor WHERE surveyor_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSurveyor
	for rows.Next() {
		var r EmeaHullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.GrossWeightKg, &r.InsuredName, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullSurveyorByRatePct returns every emea hull surveyor matching the rate pct.
func (s *Store) FindEmeaHullSurveyorByRatePct(ctx context.Context, ratePct float64) ([]EmeaHullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, gross_weight_kg, insured_name, created_ts, approved_flag
		FROM qnm.emea_hull_surveyor WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSurveyorByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSurveyor
	for rows.Next() {
		var r EmeaHullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.GrossWeightKg, &r.InsuredName, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullSurveyorWithinTolerance2 re-rates emea hull surveyor after the broker amends the slip.
func IsEmeaHullSurveyorWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaHullSurveyorByCountryCode returns every emea hull surveyor matching the country code.
func (s *Store) FindEmeaHullSurveyorByCountryCode(ctx context.Context, countryCode string) ([]EmeaHullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, gross_weight_kg, insured_name, created_ts, approved_flag
		FROM qnm.emea_hull_surveyor WHERE country_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSurveyorByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSurveyor
	for rows.Next() {
		var r EmeaHullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.GrossWeightKg, &r.InsuredName, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullSurveyorWithinLimit3 extracts emea hull surveyor when the vessel changes flag.
func IsEmeaHullSurveyorWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaHullSurveyorByRatePct2 returns every emea hull surveyor matching the rate pct.
func (s *Store) FindEmeaHullSurveyorByRatePct2(ctx context.Context, ratePct float64) ([]EmeaHullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, gross_weight_kg, insured_name, created_ts, approved_flag
		FROM qnm.emea_hull_surveyor WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSurveyorByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSurveyor
	for rows.Next() {
		var r EmeaHullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.GrossWeightKg, &r.InsuredName, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullSurveyorByInsuredName returns every emea hull surveyor matching the insured name.
func (s *Store) FindEmeaHullSurveyorByInsuredName(ctx context.Context, insuredName string) ([]EmeaHullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, gross_weight_kg, insured_name, created_ts, approved_flag
		FROM qnm.emea_hull_surveyor WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSurveyorByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSurveyor
	for rows.Next() {
		var r EmeaHullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.GrossWeightKg, &r.InsuredName, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullSurveyorWithinAuthority allocates emea hull surveyor for the quarter-end accrual.
func IsEmeaHullSurveyorWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaHullSurveyorByQuantity returns every emea hull surveyor matching the quantity.
func (s *Store) FindEmeaHullSurveyorByQuantity(ctx context.Context, quantity int) ([]EmeaHullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, gross_weight_kg, insured_name, created_ts, approved_flag
		FROM qnm.emea_hull_surveyor WHERE quantity = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSurveyorByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSurveyor
	for rows.Next() {
		var r EmeaHullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.GrossWeightKg, &r.InsuredName, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

