// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineCoverageByCoverageNo returns every emea marine coverage matching the coverage no.
func (s *Store) FindEmeaMarineCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaMarineCoverage, error) {
	const q = `SELECT coverage_no, marine_ref, updated_ts, sum_insured, priority, cancelled_flag
		FROM qnm.emea_marine_coverage WHERE coverage_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCoverage
	for rows.Next() {
		var r EmeaMarineCoverage
		if err := rows.Scan(&r.CoverageNo, &r.MarineRef, &r.UpdatedTs, &r.SumInsured, &r.Priority, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineCoverageByCoverageNo2 returns every emea marine coverage matching the coverage no.
func (s *Store) FindEmeaMarineCoverageByCoverageNo2(ctx context.Context, coverageNo string) ([]EmeaMarineCoverage, error) {
	const q = `SELECT coverage_no, marine_ref, updated_ts, sum_insured, priority, cancelled_flag
		FROM qnm.emea_marine_coverage WHERE coverage_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCoverageByCoverageNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCoverage
	for rows.Next() {
		var r EmeaMarineCoverage
		if err := rows.Scan(&r.CoverageNo, &r.MarineRef, &r.UpdatedTs, &r.SumInsured, &r.Priority, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineCoverageWithinAuthority2 enriches emea marine coverage so finance can reconcile.
func IsEmeaMarineCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinAuthority3 re-rates emea marine coverage once the treaty year rolls over.
func IsEmeaMarineCoverageWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaMarineCoverageByReserveAmount returns every emea marine coverage matching the reserve amount.
func (s *Store) FindEmeaMarineCoverageByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaMarineCoverage, error) {
	const q = `SELECT coverage_no, marine_ref, updated_ts, sum_insured, priority, cancelled_flag
		FROM qnm.emea_marine_coverage WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCoverageByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCoverage
	for rows.Next() {
		var r EmeaMarineCoverage
		if err := rows.Scan(&r.CoverageNo, &r.MarineRef, &r.UpdatedTs, &r.SumInsured, &r.Priority, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineCoverageWithinLimit2 flags emea marine coverage for the claims handler queue.
func IsEmeaMarineCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

