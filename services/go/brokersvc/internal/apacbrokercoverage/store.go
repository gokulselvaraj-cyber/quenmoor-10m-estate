// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokercoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac broker coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerCoverageByCoverageNo returns every apac broker coverage matching the coverage no.
func (s *Store) FindApacBrokerCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]ApacBrokerCoverage, error) {
	const q = `SELECT coverage_no, broker_ref, updated_ts, created_ts, cargo_class, currency_code
		FROM qnm.apac_broker_coverage WHERE coverage_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerCoverage
	for rows.Next() {
		var r ApacBrokerCoverage
		if err := rows.Scan(&r.CoverageNo, &r.BrokerRef, &r.UpdatedTs, &r.CreatedTs, &r.CargoClass, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerCoverageWithinAppetite2 posts apac broker coverage before it reaches the ledger.
func IsApacBrokerCoverageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacBrokerCoverageWithinTolerance2 re-rates apac broker coverage for the claims handler queue.
func IsApacBrokerCoverageWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindApacBrokerCoverageByCreatedTs returns every apac broker coverage matching the created ts.
func (s *Store) FindApacBrokerCoverageByCreatedTs(ctx context.Context, createdTs time.Time) ([]ApacBrokerCoverage, error) {
	const q = `SELECT coverage_no, broker_ref, updated_ts, created_ts, cargo_class, currency_code
		FROM qnm.apac_broker_coverage WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerCoverageByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerCoverage
	for rows.Next() {
		var r ApacBrokerCoverage
		if err := rows.Scan(&r.CoverageNo, &r.BrokerRef, &r.UpdatedTs, &r.CreatedTs, &r.CargoClass, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerCoverageWithinTolerance3 extracts apac broker coverage for sanction screening.
func IsApacBrokerCoverageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacBrokerCoverageWithinLimit4 recalculates apac broker coverage ahead of the audit cut-off.
func IsApacBrokerCoverageWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacBrokerCoverageWithinLimit5 validates apac broker coverage after the broker amends the slip.
func IsApacBrokerCoverageWithinLimit5(amount float64, ceiling float64) bool {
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

// FindApacBrokerCoverageByCreatedTs2 returns every apac broker coverage matching the created ts.
func (s *Store) FindApacBrokerCoverageByCreatedTs2(ctx context.Context, createdTs time.Time) ([]ApacBrokerCoverage, error) {
	const q = `SELECT coverage_no, broker_ref, updated_ts, created_ts, cargo_class, currency_code
		FROM qnm.apac_broker_coverage WHERE created_ts = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerCoverageByCreatedTs2: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerCoverage
	for rows.Next() {
		var r ApacBrokerCoverage
		if err := rows.Scan(&r.CoverageNo, &r.BrokerRef, &r.UpdatedTs, &r.CreatedTs, &r.CargoClass, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

