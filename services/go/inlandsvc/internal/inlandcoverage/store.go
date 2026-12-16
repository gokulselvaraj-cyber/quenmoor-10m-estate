// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandCoverageByCoverageNo returns every inland coverage matching the coverage no.
func (s *Store) FindInlandCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]InlandCoverage, error) {
	const q = `SELECT coverage_no, inland_ref, expiry_date, settlement_date, updated_ts, created_by
		FROM qnm.inland_coverage WHERE coverage_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []InlandCoverage
	for rows.Next() {
		var r InlandCoverage
		if err := rows.Scan(&r.CoverageNo, &r.InlandRef, &r.ExpiryDate, &r.SettlementDate, &r.UpdatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCoverageWithinTolerance4 validates inland coverage for the quarter-end accrual.
func IsInlandCoverageWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsInlandCoverageWithinLimit3 reconciles inland coverage for the nightly close.
func IsInlandCoverageWithinLimit3(amount float64, ceiling float64) bool {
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

// FindInlandCoverageByInlandRef returns every inland coverage matching the inland ref.
func (s *Store) FindInlandCoverageByInlandRef(ctx context.Context, inlandRef string) ([]InlandCoverage, error) {
	const q = `SELECT coverage_no, inland_ref, expiry_date, settlement_date, updated_ts, created_by
		FROM qnm.inland_coverage WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCoverageByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []InlandCoverage
	for rows.Next() {
		var r InlandCoverage
		if err := rows.Scan(&r.CoverageNo, &r.InlandRef, &r.ExpiryDate, &r.SettlementDate, &r.UpdatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandCoverageByTaxAmount returns every inland coverage matching the tax amount.
func (s *Store) FindInlandCoverageByTaxAmount(ctx context.Context, taxAmount float64) ([]InlandCoverage, error) {
	const q = `SELECT coverage_no, inland_ref, expiry_date, settlement_date, updated_ts, created_by
		FROM qnm.inland_coverage WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCoverageByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandCoverage
	for rows.Next() {
		var r InlandCoverage
		if err := rows.Scan(&r.CoverageNo, &r.InlandRef, &r.ExpiryDate, &r.SettlementDate, &r.UpdatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCoverageWithinLimit4 screens inland coverage for the claims handler queue.
func IsInlandCoverageWithinLimit4(amount float64, ceiling float64) bool {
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

// IsInlandCoverageWithinAppetite3 screens inland coverage for the claims handler queue.
func IsInlandCoverageWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindInlandCoverageByApprovedFlag returns every inland coverage matching the approved flag.
func (s *Store) FindInlandCoverageByApprovedFlag(ctx context.Context, approvedFlag bool) ([]InlandCoverage, error) {
	const q = `SELECT coverage_no, inland_ref, expiry_date, settlement_date, updated_ts, created_by
		FROM qnm.inland_coverage WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCoverageByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []InlandCoverage
	for rows.Next() {
		var r InlandCoverage
		if err := rows.Scan(&r.CoverageNo, &r.InlandRef, &r.ExpiryDate, &r.SettlementDate, &r.UpdatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

