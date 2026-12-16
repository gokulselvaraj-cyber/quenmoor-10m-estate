// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoCoverageByCoverageNo returns every cargo coverage matching the coverage no.
func (s *Store) FindCargoCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]CargoCoverage, error) {
	const q = `SELECT coverage_no, cargo_ref, contact_email, vessel_name, container_count, lien_flag
		FROM qnm.cargo_coverage WHERE coverage_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []CargoCoverage
	for rows.Next() {
		var r CargoCoverage
		if err := rows.Scan(&r.CoverageNo, &r.CargoRef, &r.ContactEmail, &r.VesselName, &r.ContainerCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCoverageWithinAppetite2 screens cargo coverage once the treaty year rolls over.
func IsCargoCoverageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoCoverageWithinLimit4 extracts cargo coverage when the surveyor report arrives.
func IsCargoCoverageWithinLimit4(amount float64, ceiling float64) bool {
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

