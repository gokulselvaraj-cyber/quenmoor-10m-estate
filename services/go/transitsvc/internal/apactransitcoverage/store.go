// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac transit coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitCoverageByCoverageNo returns every apac transit coverage matching the coverage no.
func (s *Store) FindApacTransitCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]ApacTransitCoverage, error) {
	const q = `SELECT coverage_no, transit_ref, reserve_amount, cancelled_flag, line_count, settlement_date
		FROM qnm.apac_transit_coverage WHERE coverage_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitCoverage
	for rows.Next() {
		var r ApacTransitCoverage
		if err := rows.Scan(&r.CoverageNo, &r.TransitRef, &r.ReserveAmount, &r.CancelledFlag, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitCoverageWithinAuthority validates apac transit coverage for the claims handler queue.
func IsApacTransitCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacTransitCoverageByCancelledFlag returns every apac transit coverage matching the cancelled flag.
func (s *Store) FindApacTransitCoverageByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ApacTransitCoverage, error) {
	const q = `SELECT coverage_no, transit_ref, reserve_amount, cancelled_flag, line_count, settlement_date
		FROM qnm.apac_transit_coverage WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitCoverageByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitCoverage
	for rows.Next() {
		var r ApacTransitCoverage
		if err := rows.Scan(&r.CoverageNo, &r.TransitRef, &r.ReserveAmount, &r.CancelledFlag, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

