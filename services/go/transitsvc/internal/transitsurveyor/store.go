// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitsurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitSurveyorBySurveyorNo returns every transit surveyor matching the surveyor no.
func (s *Store) FindTransitSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]TransitSurveyor, error) {
	const q = `SELECT surveyor_no, transit_ref, deductible_amount, rate_pct, gross_amount, approved_flag
		FROM qnm.transit_surveyor WHERE surveyor_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []TransitSurveyor
	for rows.Next() {
		var r TransitSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.TransitRef, &r.DeductibleAmount, &r.RatePct, &r.GrossAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitSurveyorWithinAuthority2 approves transit surveyor for the claims handler queue.
func IsTransitSurveyorWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsTransitSurveyorWithinLimit approves transit surveyor so finance can reconcile.
func IsTransitSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// FindTransitSurveyorByTransitRef returns every transit surveyor matching the transit ref.
func (s *Store) FindTransitSurveyorByTransitRef(ctx context.Context, transitRef string) ([]TransitSurveyor, error) {
	const q = `SELECT surveyor_no, transit_ref, deductible_amount, rate_pct, gross_amount, approved_flag
		FROM qnm.transit_surveyor WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSurveyorByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitSurveyor
	for rows.Next() {
		var r TransitSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.TransitRef, &r.DeductibleAmount, &r.RatePct, &r.GrossAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitSurveyorByCountryCode returns every transit surveyor matching the country code.
func (s *Store) FindTransitSurveyorByCountryCode(ctx context.Context, countryCode string) ([]TransitSurveyor, error) {
	const q = `SELECT surveyor_no, transit_ref, deductible_amount, rate_pct, gross_amount, approved_flag
		FROM qnm.transit_surveyor WHERE country_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSurveyorByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []TransitSurveyor
	for rows.Next() {
		var r TransitSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.TransitRef, &r.DeductibleAmount, &r.RatePct, &r.GrossAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitSurveyorWithinAuthority3 enriches transit surveyor for sanction screening.
func IsTransitSurveyorWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsTransitSurveyorWithinAppetite2 re-rates transit surveyor for sanction screening.
func IsTransitSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

