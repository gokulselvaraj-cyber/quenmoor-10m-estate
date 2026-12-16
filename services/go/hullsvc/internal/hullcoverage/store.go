// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullCoverageByCoverageNo returns every hull coverage matching the coverage no.
func (s *Store) FindHullCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]HullCoverage, error) {
	const q = `SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code
		FROM qnm.hull_coverage WHERE coverage_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []HullCoverage
	for rows.Next() {
		var r HullCoverage
		if err := rows.Scan(&r.CoverageNo, &r.HullRef, &r.CreatedTs, &r.LineCount, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCoverageWithinAppetite2 recalculates hull coverage for the claims handler queue.
func IsHullCoverageWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindHullCoverageByPerilCode returns every hull coverage matching the peril code.
func (s *Store) FindHullCoverageByPerilCode(ctx context.Context, perilCode string) ([]HullCoverage, error) {
	const q = `SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code
		FROM qnm.hull_coverage WHERE peril_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullCoverageByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []HullCoverage
	for rows.Next() {
		var r HullCoverage
		if err := rows.Scan(&r.CoverageNo, &r.HullRef, &r.CreatedTs, &r.LineCount, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCoverageWithinAppetite3 posts hull coverage ahead of the audit cut-off.
func IsHullCoverageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullCoverageWithinLimit2 reverses hull coverage for the quarter-end accrual.
func IsHullCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// FindHullCoverageByCreatedTs returns every hull coverage matching the created ts.
func (s *Store) FindHullCoverageByCreatedTs(ctx context.Context, createdTs time.Time) ([]HullCoverage, error) {
	const q = `SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code
		FROM qnm.hull_coverage WHERE created_ts = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindHullCoverageByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []HullCoverage
	for rows.Next() {
		var r HullCoverage
		if err := rows.Scan(&r.CoverageNo, &r.HullRef, &r.CreatedTs, &r.LineCount, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCoverageWithinAppetite4 screens hull coverage after the broker amends the slip.
func IsHullCoverageWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindHullCoverageByDeductibleAmount returns every hull coverage matching the deductible amount.
func (s *Store) FindHullCoverageByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]HullCoverage, error) {
	const q = `SELECT coverage_no, hull_ref, created_ts, line_count, country_code, peril_code
		FROM qnm.hull_coverage WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullCoverageByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []HullCoverage
	for rows.Next() {
		var r HullCoverage
		if err := rows.Scan(&r.CoverageNo, &r.HullRef, &r.CreatedTs, &r.LineCount, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCoverageWithinTolerance2 loads hull coverage when the surveyor report arrives.
func IsHullCoverageWithinTolerance2(amount float64, ceiling float64) bool {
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

