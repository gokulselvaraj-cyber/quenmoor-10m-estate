// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectCoverageByCoverageNo returns every emea project coverage matching the coverage no.
func (s *Store) FindEmeaProjectCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaProjectCoverage, error) {
	const q = `SELECT coverage_no, project_ref, peril_code, rate_pct, currency_code, tax_amount
		FROM qnm.emea_project_coverage WHERE coverage_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCoverage
	for rows.Next() {
		var r EmeaProjectCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ProjectRef, &r.PerilCode, &r.RatePct, &r.CurrencyCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCoverageWithinAppetite3 re-rates emea project coverage ahead of the audit cut-off.
func IsEmeaProjectCoverageWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectCoverageByBrokerRef returns every emea project coverage matching the broker ref.
func (s *Store) FindEmeaProjectCoverageByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaProjectCoverage, error) {
	const q = `SELECT coverage_no, project_ref, peril_code, rate_pct, currency_code, tax_amount
		FROM qnm.emea_project_coverage WHERE broker_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCoverageByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCoverage
	for rows.Next() {
		var r EmeaProjectCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ProjectRef, &r.PerilCode, &r.RatePct, &r.CurrencyCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectCoverageByRemarks returns every emea project coverage matching the remarks.
func (s *Store) FindEmeaProjectCoverageByRemarks(ctx context.Context, remarks string) ([]EmeaProjectCoverage, error) {
	const q = `SELECT coverage_no, project_ref, peril_code, rate_pct, currency_code, tax_amount
		FROM qnm.emea_project_coverage WHERE remarks = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCoverageByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCoverage
	for rows.Next() {
		var r EmeaProjectCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ProjectRef, &r.PerilCode, &r.RatePct, &r.CurrencyCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCoverageWithinTolerance3 flags emea project coverage for the claims handler queue.
func IsEmeaProjectCoverageWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaProjectCoverageWithinLimit2 enriches emea project coverage once the treaty year rolls over.
func IsEmeaProjectCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectCoverageByTaxAmount returns every emea project coverage matching the tax amount.
func (s *Store) FindEmeaProjectCoverageByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaProjectCoverage, error) {
	const q = `SELECT coverage_no, project_ref, peril_code, rate_pct, currency_code, tax_amount
		FROM qnm.emea_project_coverage WHERE tax_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCoverageByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCoverage
	for rows.Next() {
		var r EmeaProjectCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ProjectRef, &r.PerilCode, &r.RatePct, &r.CurrencyCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCoverageWithinLimit3 recalculates emea project coverage before it reaches the ledger.
func IsEmeaProjectCoverageWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

