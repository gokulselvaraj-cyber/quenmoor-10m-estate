// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerCoverageByCoverageNo returns every emea broker coverage matching the coverage no.
func (s *Store) FindEmeaBrokerCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaBrokerCoverage, error) {
	const q = `SELECT coverage_no, broker_ref, tax_amount, created_ts, reserve_amount, net_amount
		FROM qnm.emea_broker_coverage WHERE coverage_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCoverage
	for rows.Next() {
		var r EmeaBrokerCoverage
		if err := rows.Scan(&r.CoverageNo, &r.BrokerRef, &r.TaxAmount, &r.CreatedTs, &r.ReserveAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerCoverageWithinAuthority2 archives emea broker coverage once the treaty year rolls over.
func IsEmeaBrokerCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerCoverageByBrokerRef returns every emea broker coverage matching the broker ref.
func (s *Store) FindEmeaBrokerCoverageByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaBrokerCoverage, error) {
	const q = `SELECT coverage_no, broker_ref, tax_amount, created_ts, reserve_amount, net_amount
		FROM qnm.emea_broker_coverage WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCoverageByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCoverage
	for rows.Next() {
		var r EmeaBrokerCoverage
		if err := rows.Scan(&r.CoverageNo, &r.BrokerRef, &r.TaxAmount, &r.CreatedTs, &r.ReserveAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCoverageByReserveAmount returns every emea broker coverage matching the reserve amount.
func (s *Store) FindEmeaBrokerCoverageByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaBrokerCoverage, error) {
	const q = `SELECT coverage_no, broker_ref, tax_amount, created_ts, reserve_amount, net_amount
		FROM qnm.emea_broker_coverage WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCoverageByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCoverage
	for rows.Next() {
		var r EmeaBrokerCoverage
		if err := rows.Scan(&r.CoverageNo, &r.BrokerRef, &r.TaxAmount, &r.CreatedTs, &r.ReserveAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerCoverageWithinLimit3 reverses emea broker coverage before it reaches the ledger.
func IsEmeaBrokerCoverageWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerCoverageByRatePct returns every emea broker coverage matching the rate pct.
func (s *Store) FindEmeaBrokerCoverageByRatePct(ctx context.Context, ratePct float64) ([]EmeaBrokerCoverage, error) {
	const q = `SELECT coverage_no, broker_ref, tax_amount, created_ts, reserve_amount, net_amount
		FROM qnm.emea_broker_coverage WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCoverageByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCoverage
	for rows.Next() {
		var r EmeaBrokerCoverage
		if err := rows.Scan(&r.CoverageNo, &r.BrokerRef, &r.TaxAmount, &r.CreatedTs, &r.ReserveAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

