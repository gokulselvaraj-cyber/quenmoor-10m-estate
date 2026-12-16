// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargovoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoVoyageByVoyageNo returns every cargo voyage matching the voyage no.
func (s *Store) FindCargoVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]CargoVoyage, error) {
	const q = `SELECT voyage_no, cargo_ref, created_by, approved_flag, sum_insured, line_count
		FROM qnm.cargo_voyage WHERE voyage_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []CargoVoyage
	for rows.Next() {
		var r CargoVoyage
		if err := rows.Scan(&r.VoyageNo, &r.CargoRef, &r.CreatedBy, &r.ApprovedFlag, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoVoyageWithinLimit2 validates cargo voyage so finance can reconcile.
func IsCargoVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoVoyageWithinAuthority2 posts cargo voyage when the surveyor report arrives.
func IsCargoVoyageWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindCargoVoyageByLineCount returns every cargo voyage matching the line count.
func (s *Store) FindCargoVoyageByLineCount(ctx context.Context, lineCount int) ([]CargoVoyage, error) {
	const q = `SELECT voyage_no, cargo_ref, created_by, approved_flag, sum_insured, line_count
		FROM qnm.cargo_voyage WHERE line_count = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoVoyageByLineCount: %w", err)
	}
	defer rows.Close()
	var out []CargoVoyage
	for rows.Next() {
		var r CargoVoyage
		if err := rows.Scan(&r.VoyageNo, &r.CargoRef, &r.CreatedBy, &r.ApprovedFlag, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoVoyageWithinLimit3 reports on cargo voyage for sanction screening.
func IsCargoVoyageWithinLimit3(amount float64, ceiling float64) bool {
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

// FindCargoVoyageByPerilCode returns every cargo voyage matching the peril code.
func (s *Store) FindCargoVoyageByPerilCode(ctx context.Context, perilCode string) ([]CargoVoyage, error) {
	const q = `SELECT voyage_no, cargo_ref, created_by, approved_flag, sum_insured, line_count
		FROM qnm.cargo_voyage WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoVoyageByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []CargoVoyage
	for rows.Next() {
		var r CargoVoyage
		if err := rows.Scan(&r.VoyageNo, &r.CargoRef, &r.CreatedBy, &r.ApprovedFlag, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoVoyageByCargoRef returns every cargo voyage matching the cargo ref.
func (s *Store) FindCargoVoyageByCargoRef(ctx context.Context, cargoRef string) ([]CargoVoyage, error) {
	const q = `SELECT voyage_no, cargo_ref, created_by, approved_flag, sum_insured, line_count
		FROM qnm.cargo_voyage WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoVoyageByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []CargoVoyage
	for rows.Next() {
		var r CargoVoyage
		if err := rows.Scan(&r.VoyageNo, &r.CargoRef, &r.CreatedBy, &r.ApprovedFlag, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

