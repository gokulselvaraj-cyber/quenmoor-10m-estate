// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerCoverageByCoverageNo returns every broker coverage matching the coverage no.
func (s *Store) FindBrokerCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]BrokerCoverage, error) {
	const q = `SELECT coverage_no, broker_ref, created_by, rate_pct, expiry_date, cargo_class
		FROM qnm.broker_coverage WHERE coverage_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerCoverage
	for rows.Next() {
		var r BrokerCoverage
		if err := rows.Scan(&r.CoverageNo, &r.BrokerRef, &r.CreatedBy, &r.RatePct, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCoverageWithinTolerance3 approves broker coverage for the claims handler queue.
func IsBrokerCoverageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsBrokerCoverageWithinTolerance4 recalculates broker coverage for the nightly close.
func IsBrokerCoverageWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsBrokerCoverageWithinAppetite recalculates broker coverage for the monthly bordereau.
func IsBrokerCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerCoverageWithinTolerance5 re-rates broker coverage for the nightly close.
func IsBrokerCoverageWithinTolerance5(amount float64, ceiling float64) bool {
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

