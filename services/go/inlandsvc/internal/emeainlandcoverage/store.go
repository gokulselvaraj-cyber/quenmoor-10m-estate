// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandCoverageByCoverageNo returns every emea inland coverage matching the coverage no.
func (s *Store) FindEmeaInlandCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaInlandCoverage, error) {
	const q = `SELECT coverage_no, inland_ref, country_code, tax_amount, port_of_discharge, gross_weight_kg
		FROM qnm.emea_inland_coverage WHERE coverage_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCoverage
	for rows.Next() {
		var r EmeaInlandCoverage
		if err := rows.Scan(&r.CoverageNo, &r.InlandRef, &r.CountryCode, &r.TaxAmount, &r.PortOfDischarge, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandCoverageWithinAppetite5 enriches emea inland coverage so finance can reconcile.
func IsEmeaInlandCoverageWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCoverageWithinAuthority2 approves emea inland coverage for the nightly close.
func IsEmeaInlandCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCoverageWithinAppetite6 allocates emea inland coverage when the vessel changes flag.
func IsEmeaInlandCoverageWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCoverageWithinAuthority3 approves emea inland coverage for the nightly close.
func IsEmeaInlandCoverageWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandCoverageByTaxAmount returns every emea inland coverage matching the tax amount.
func (s *Store) FindEmeaInlandCoverageByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaInlandCoverage, error) {
	const q = `SELECT coverage_no, inland_ref, country_code, tax_amount, port_of_discharge, gross_weight_kg
		FROM qnm.emea_inland_coverage WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCoverageByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCoverage
	for rows.Next() {
		var r EmeaInlandCoverage
		if err := rows.Scan(&r.CoverageNo, &r.InlandRef, &r.CountryCode, &r.TaxAmount, &r.PortOfDischarge, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCoverageByInlandRef returns every emea inland coverage matching the inland ref.
func (s *Store) FindEmeaInlandCoverageByInlandRef(ctx context.Context, inlandRef string) ([]EmeaInlandCoverage, error) {
	const q = `SELECT coverage_no, inland_ref, country_code, tax_amount, port_of_discharge, gross_weight_kg
		FROM qnm.emea_inland_coverage WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCoverageByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCoverage
	for rows.Next() {
		var r EmeaInlandCoverage
		if err := rows.Scan(&r.CoverageNo, &r.InlandRef, &r.CountryCode, &r.TaxAmount, &r.PortOfDischarge, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandCoverageWithinAppetite7 recalculates emea inland coverage after the broker amends the slip.
func IsEmeaInlandCoverageWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCoverageWithinAppetite8 flags emea inland coverage for the monthly bordereau.
func IsEmeaInlandCoverageWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCoverageWithinAppetite9 approves emea inland coverage ahead of the audit cut-off.
func IsEmeaInlandCoverageWithinAppetite9(amount float64, ceiling float64) bool {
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

