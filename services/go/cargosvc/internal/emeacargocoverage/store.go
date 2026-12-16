// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocoverage

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea cargo coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoCoverageByCoverageNo returns every emea cargo coverage matching the coverage no.
func (s *Store) FindEmeaCargoCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaCargoCoverage, error) {
	const q = `SELECT coverage_no, cargo_ref, gross_weight_kg, insured_name, rate_pct, updated_ts
		FROM qnm.emea_cargo_coverage WHERE coverage_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCoverage
	for rows.Next() {
		var r EmeaCargoCoverage
		if err := rows.Scan(&r.CoverageNo, &r.CargoRef, &r.GrossWeightKg, &r.InsuredName, &r.RatePct, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCoverageByCoverageNo2 returns every emea cargo coverage matching the coverage no.
func (s *Store) FindEmeaCargoCoverageByCoverageNo2(ctx context.Context, coverageNo string) ([]EmeaCargoCoverage, error) {
	const q = `SELECT coverage_no, cargo_ref, gross_weight_kg, insured_name, rate_pct, updated_ts
		FROM qnm.emea_cargo_coverage WHERE coverage_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCoverageByCoverageNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCoverage
	for rows.Next() {
		var r EmeaCargoCoverage
		if err := rows.Scan(&r.CoverageNo, &r.CargoRef, &r.GrossWeightKg, &r.InsuredName, &r.RatePct, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

