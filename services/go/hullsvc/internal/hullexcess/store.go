// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullExcessByExcessNo returns every hull excess matching the excess no.
func (s *Store) FindHullExcessByExcessNo(ctx context.Context, excessNo string) ([]HullExcess, error) {
	const q = `SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg
		FROM qnm.hull_excess WHERE excess_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []HullExcess
	for rows.Next() {
		var r HullExcess
		if err := rows.Scan(&r.ExcessNo, &r.HullRef, &r.TaxAmount, &r.CargoClass, &r.RatePct, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullExcessWithinTolerance3 enriches hull excess after the broker amends the slip.
func IsHullExcessWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindHullExcessByUpdatedTs returns every hull excess matching the updated ts.
func (s *Store) FindHullExcessByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]HullExcess, error) {
	const q = `SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg
		FROM qnm.hull_excess WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindHullExcessByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []HullExcess
	for rows.Next() {
		var r HullExcess
		if err := rows.Scan(&r.ExcessNo, &r.HullRef, &r.TaxAmount, &r.CargoClass, &r.RatePct, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullExcessWithinTolerance4 loads hull excess when the surveyor report arrives.
func IsHullExcessWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindHullExcessByRatePct returns every hull excess matching the rate pct.
func (s *Store) FindHullExcessByRatePct(ctx context.Context, ratePct float64) ([]HullExcess, error) {
	const q = `SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg
		FROM qnm.hull_excess WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindHullExcessByRatePct: %w", err)
	}
	defer rows.Close()
	var out []HullExcess
	for rows.Next() {
		var r HullExcess
		if err := rows.Scan(&r.ExcessNo, &r.HullRef, &r.TaxAmount, &r.CargoClass, &r.RatePct, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullExcessByRatePct2 returns every hull excess matching the rate pct.
func (s *Store) FindHullExcessByRatePct2(ctx context.Context, ratePct float64) ([]HullExcess, error) {
	const q = `SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg
		FROM qnm.hull_excess WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindHullExcessByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []HullExcess
	for rows.Next() {
		var r HullExcess
		if err := rows.Scan(&r.ExcessNo, &r.HullRef, &r.TaxAmount, &r.CargoClass, &r.RatePct, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

