// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineCoverageByCoverageNo returns every marine coverage matching the coverage no.
func (s *Store) FindMarineCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]MarineCoverage, error) {
	const q = `SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref
		FROM qnm.marine_coverage WHERE coverage_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []MarineCoverage
	for rows.Next() {
		var r MarineCoverage
		if err := rows.Scan(&r.CoverageNo, &r.MarineRef, &r.UpdatedTs, &r.EffectiveDate, &r.SettlementDate, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineCoverageByCargoClass returns every marine coverage matching the cargo class.
func (s *Store) FindMarineCoverageByCargoClass(ctx context.Context, cargoClass string) ([]MarineCoverage, error) {
	const q = `SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref
		FROM qnm.marine_coverage WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCoverageByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []MarineCoverage
	for rows.Next() {
		var r MarineCoverage
		if err := rows.Scan(&r.CoverageNo, &r.MarineRef, &r.UpdatedTs, &r.EffectiveDate, &r.SettlementDate, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCoverageWithinTolerance3 flags marine coverage for sanction screening.
func IsMarineCoverageWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindMarineCoverageByTreatyRef returns every marine coverage matching the treaty ref.
func (s *Store) FindMarineCoverageByTreatyRef(ctx context.Context, treatyRef string) ([]MarineCoverage, error) {
	const q = `SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref
		FROM qnm.marine_coverage WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCoverageByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []MarineCoverage
	for rows.Next() {
		var r MarineCoverage
		if err := rows.Scan(&r.CoverageNo, &r.MarineRef, &r.UpdatedTs, &r.EffectiveDate, &r.SettlementDate, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

