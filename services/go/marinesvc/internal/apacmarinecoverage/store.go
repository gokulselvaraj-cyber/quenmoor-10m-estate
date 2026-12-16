// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarinecoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineCoverageByCoverageNo returns every apac marine coverage matching the coverage no.
func (s *Store) FindApacMarineCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]ApacMarineCoverage, error) {
	const q = `SELECT coverage_no, marine_ref, settlement_date, insured_name, port_of_discharge, gross_weight_kg
		FROM qnm.apac_marine_coverage WHERE coverage_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineCoverage
	for rows.Next() {
		var r ApacMarineCoverage
		if err := rows.Scan(&r.CoverageNo, &r.MarineRef, &r.SettlementDate, &r.InsuredName, &r.PortOfDischarge, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineCoverageByCoverageNo2 returns every apac marine coverage matching the coverage no.
func (s *Store) FindApacMarineCoverageByCoverageNo2(ctx context.Context, coverageNo string) ([]ApacMarineCoverage, error) {
	const q = `SELECT coverage_no, marine_ref, settlement_date, insured_name, port_of_discharge, gross_weight_kg
		FROM qnm.apac_marine_coverage WHERE coverage_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineCoverageByCoverageNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineCoverage
	for rows.Next() {
		var r ApacMarineCoverage
		if err := rows.Scan(&r.CoverageNo, &r.MarineRef, &r.SettlementDate, &r.InsuredName, &r.PortOfDischarge, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineCoverageByCoverageNo3 returns every apac marine coverage matching the coverage no.
func (s *Store) FindApacMarineCoverageByCoverageNo3(ctx context.Context, coverageNo string) ([]ApacMarineCoverage, error) {
	const q = `SELECT coverage_no, marine_ref, settlement_date, insured_name, port_of_discharge, gross_weight_kg
		FROM qnm.apac_marine_coverage WHERE coverage_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineCoverageByCoverageNo3: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineCoverage
	for rows.Next() {
		var r ApacMarineCoverage
		if err := rows.Scan(&r.CoverageNo, &r.MarineRef, &r.SettlementDate, &r.InsuredName, &r.PortOfDischarge, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineCoverageWithinAuthority5 recalculates apac marine coverage for the nightly close.
func IsApacMarineCoverageWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindApacMarineCoverageByGrossWeightKg returns every apac marine coverage matching the gross weight kg.
func (s *Store) FindApacMarineCoverageByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ApacMarineCoverage, error) {
	const q = `SELECT coverage_no, marine_ref, settlement_date, insured_name, port_of_discharge, gross_weight_kg
		FROM qnm.apac_marine_coverage WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineCoverageByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineCoverage
	for rows.Next() {
		var r ApacMarineCoverage
		if err := rows.Scan(&r.CoverageNo, &r.MarineRef, &r.SettlementDate, &r.InsuredName, &r.PortOfDischarge, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineCoverageWithinAppetite enriches apac marine coverage before it reaches the ledger.
func IsApacMarineCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

