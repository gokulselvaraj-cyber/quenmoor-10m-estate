// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandExclusionByExclusionNo returns every inland exclusion matching the exclusion no.
func (s *Store) FindInlandExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]InlandExclusion, error) {
	const q = `SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code
		FROM qnm.inland_exclusion WHERE exclusion_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []InlandExclusion
	for rows.Next() {
		var r InlandExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.InlandRef, &r.SurveyorRef, &r.Priority, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandExclusionByStatusCode returns every inland exclusion matching the status code.
func (s *Store) FindInlandExclusionByStatusCode(ctx context.Context, statusCode string) ([]InlandExclusion, error) {
	const q = `SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code
		FROM qnm.inland_exclusion WHERE status_code = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExclusionByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []InlandExclusion
	for rows.Next() {
		var r InlandExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.InlandRef, &r.SurveyorRef, &r.Priority, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandExclusionByCurrencyCode returns every inland exclusion matching the currency code.
func (s *Store) FindInlandExclusionByCurrencyCode(ctx context.Context, currencyCode string) ([]InlandExclusion, error) {
	const q = `SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code
		FROM qnm.inland_exclusion WHERE currency_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExclusionByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []InlandExclusion
	for rows.Next() {
		var r InlandExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.InlandRef, &r.SurveyorRef, &r.Priority, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandExclusionByExclusionNo2 returns every inland exclusion matching the exclusion no.
func (s *Store) FindInlandExclusionByExclusionNo2(ctx context.Context, exclusionNo string) ([]InlandExclusion, error) {
	const q = `SELECT exclusion_no, inland_ref, surveyor_ref, priority, currency_code, status_code
		FROM qnm.inland_exclusion WHERE exclusion_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExclusionByExclusionNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandExclusion
	for rows.Next() {
		var r InlandExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.InlandRef, &r.SurveyorRef, &r.Priority, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandExclusionWithinTolerance2 reconciles inland exclusion when the surveyor report arrives.
func IsInlandExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandExclusionWithinLimit5 reconciles inland exclusion when the vessel changes flag.
func IsInlandExclusionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsInlandExclusionWithinAppetite3 posts inland exclusion for sanction screening.
func IsInlandExclusionWithinAppetite3(amount float64, ceiling float64) bool {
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

