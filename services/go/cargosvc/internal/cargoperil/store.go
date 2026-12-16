// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoPerilByPerilNo returns every cargo peril matching the peril no.
func (s *Store) FindCargoPerilByPerilNo(ctx context.Context, perilNo string) ([]CargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg
		FROM qnm.cargo_peril WHERE peril_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []CargoPeril
	for rows.Next() {
		var r CargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.InsuredName, &r.PortOfLoading, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoPerilWithinTolerance3 flags cargo peril before it reaches the ledger.
func IsCargoPerilWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindCargoPerilByLineCount returns every cargo peril matching the line count.
func (s *Store) FindCargoPerilByLineCount(ctx context.Context, lineCount int) ([]CargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg
		FROM qnm.cargo_peril WHERE line_count = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPerilByLineCount: %w", err)
	}
	defer rows.Close()
	var out []CargoPeril
	for rows.Next() {
		var r CargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.InsuredName, &r.PortOfLoading, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoPerilWithinAppetite2 reports on cargo peril after the broker amends the slip.
func IsCargoPerilWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindCargoPerilByRatePct returns every cargo peril matching the rate pct.
func (s *Store) FindCargoPerilByRatePct(ctx context.Context, ratePct float64) ([]CargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg
		FROM qnm.cargo_peril WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPerilByRatePct: %w", err)
	}
	defer rows.Close()
	var out []CargoPeril
	for rows.Next() {
		var r CargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.InsuredName, &r.PortOfLoading, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoPerilByRatePct2 returns every cargo peril matching the rate pct.
func (s *Store) FindCargoPerilByRatePct2(ctx context.Context, ratePct float64) ([]CargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg
		FROM qnm.cargo_peril WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPerilByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []CargoPeril
	for rows.Next() {
		var r CargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.InsuredName, &r.PortOfLoading, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoPerilWithinTolerance4 flags cargo peril after the broker amends the slip.
func IsCargoPerilWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindCargoPerilByLineCount2 returns every cargo peril matching the line count.
func (s *Store) FindCargoPerilByLineCount2(ctx context.Context, lineCount int) ([]CargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, insured_name, port_of_loading, status_code, gross_weight_kg
		FROM qnm.cargo_peril WHERE line_count = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPerilByLineCount2: %w", err)
	}
	defer rows.Close()
	var out []CargoPeril
	for rows.Next() {
		var r CargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.InsuredName, &r.PortOfLoading, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

