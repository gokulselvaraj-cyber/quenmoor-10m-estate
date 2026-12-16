// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullCoverageByCoverageNo returns every emea hull coverage matching the coverage no.
func (s *Store) FindEmeaHullCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaHullCoverage, error) {
	const q = `SELECT coverage_no, hull_ref, gross_amount, deductible_amount, status_code, quantity
		FROM qnm.emea_hull_coverage WHERE coverage_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCoverage
	for rows.Next() {
		var r EmeaHullCoverage
		if err := rows.Scan(&r.CoverageNo, &r.HullRef, &r.GrossAmount, &r.DeductibleAmount, &r.StatusCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCoverageWithinLimit2 enriches emea hull coverage for sanction screening.
func IsEmeaHullCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaHullCoverageByStatusCode returns every emea hull coverage matching the status code.
func (s *Store) FindEmeaHullCoverageByStatusCode(ctx context.Context, statusCode string) ([]EmeaHullCoverage, error) {
	const q = `SELECT coverage_no, hull_ref, gross_amount, deductible_amount, status_code, quantity
		FROM qnm.emea_hull_coverage WHERE status_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCoverageByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCoverage
	for rows.Next() {
		var r EmeaHullCoverage
		if err := rows.Scan(&r.CoverageNo, &r.HullRef, &r.GrossAmount, &r.DeductibleAmount, &r.StatusCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCoverageByRatePct returns every emea hull coverage matching the rate pct.
func (s *Store) FindEmeaHullCoverageByRatePct(ctx context.Context, ratePct float64) ([]EmeaHullCoverage, error) {
	const q = `SELECT coverage_no, hull_ref, gross_amount, deductible_amount, status_code, quantity
		FROM qnm.emea_hull_coverage WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCoverageByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCoverage
	for rows.Next() {
		var r EmeaHullCoverage
		if err := rows.Scan(&r.CoverageNo, &r.HullRef, &r.GrossAmount, &r.DeductibleAmount, &r.StatusCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

