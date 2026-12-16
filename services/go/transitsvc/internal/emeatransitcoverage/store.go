// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea transit coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitCoverageByCoverageNo returns every emea transit coverage matching the coverage no.
func (s *Store) FindEmeaTransitCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaTransitCoverage, error) {
	const q = `SELECT coverage_no, transit_ref, expiry_date, tax_amount, net_amount, treaty_ref
		FROM qnm.emea_transit_coverage WHERE coverage_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCoverage
	for rows.Next() {
		var r EmeaTransitCoverage
		if err := rows.Scan(&r.CoverageNo, &r.TransitRef, &r.ExpiryDate, &r.TaxAmount, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCoverageWithinAuthority2 validates emea transit coverage so finance can reconcile.
func IsEmeaTransitCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCoverageWithinAuthority3 extracts emea transit coverage for the quarter-end accrual.
func IsEmeaTransitCoverageWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitCoverageByTaxAmount returns every emea transit coverage matching the tax amount.
func (s *Store) FindEmeaTransitCoverageByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaTransitCoverage, error) {
	const q = `SELECT coverage_no, transit_ref, expiry_date, tax_amount, net_amount, treaty_ref
		FROM qnm.emea_transit_coverage WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCoverageByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCoverage
	for rows.Next() {
		var r EmeaTransitCoverage
		if err := rows.Scan(&r.CoverageNo, &r.TransitRef, &r.ExpiryDate, &r.TaxAmount, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCoverageByCreatedTs returns every emea transit coverage matching the created ts.
func (s *Store) FindEmeaTransitCoverageByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaTransitCoverage, error) {
	const q = `SELECT coverage_no, transit_ref, expiry_date, tax_amount, net_amount, treaty_ref
		FROM qnm.emea_transit_coverage WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCoverageByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCoverage
	for rows.Next() {
		var r EmeaTransitCoverage
		if err := rows.Scan(&r.CoverageNo, &r.TransitRef, &r.ExpiryDate, &r.TaxAmount, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

