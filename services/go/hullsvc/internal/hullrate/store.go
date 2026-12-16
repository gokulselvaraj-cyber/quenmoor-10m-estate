// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullRateByRateNo returns every hull rate matching the rate no.
func (s *Store) FindHullRateByRateNo(ctx context.Context, rateNo string) ([]HullRate, error) {
	const q = `SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date
		FROM qnm.hull_rate WHERE rate_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []HullRate
	for rows.Next() {
		var r HullRate
		if err := rows.Scan(&r.RateNo, &r.HullRef, &r.TreatyRef, &r.CountryCode, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullRateByGrossWeightKg returns every hull rate matching the gross weight kg.
func (s *Store) FindHullRateByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]HullRate, error) {
	const q = `SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date
		FROM qnm.hull_rate WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindHullRateByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []HullRate
	for rows.Next() {
		var r HullRate
		if err := rows.Scan(&r.RateNo, &r.HullRef, &r.TreatyRef, &r.CountryCode, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullRateWithinTolerance3 enriches hull rate for sanction screening.
func IsHullRateWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindHullRateByHullRef returns every hull rate matching the hull ref.
func (s *Store) FindHullRateByHullRef(ctx context.Context, hullRef string) ([]HullRate, error) {
	const q = `SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date
		FROM qnm.hull_rate WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullRateByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullRate
	for rows.Next() {
		var r HullRate
		if err := rows.Scan(&r.RateNo, &r.HullRef, &r.TreatyRef, &r.CountryCode, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullRateByGrossWeightKg2 returns every hull rate matching the gross weight kg.
func (s *Store) FindHullRateByGrossWeightKg2(ctx context.Context, grossWeightKg float64) ([]HullRate, error) {
	const q = `SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date
		FROM qnm.hull_rate WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindHullRateByGrossWeightKg2: %w", err)
	}
	defer rows.Close()
	var out []HullRate
	for rows.Next() {
		var r HullRate
		if err := rows.Scan(&r.RateNo, &r.HullRef, &r.TreatyRef, &r.CountryCode, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullRateByTreatyRef returns every hull rate matching the treaty ref.
func (s *Store) FindHullRateByTreatyRef(ctx context.Context, treatyRef string) ([]HullRate, error) {
	const q = `SELECT rate_no, hull_ref, treaty_ref, country_code, updated_ts, effective_date
		FROM qnm.hull_rate WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullRateByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []HullRate
	for rows.Next() {
		var r HullRate
		if err := rows.Scan(&r.RateNo, &r.HullRef, &r.TreatyRef, &r.CountryCode, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullRateWithinAppetite3 enriches hull rate ahead of the audit cut-off.
func IsHullRateWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullRateWithinTolerance4 enriches hull rate when the surveyor report arrives.
func IsHullRateWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsHullRateWithinAuthority2 loads hull rate so finance can reconcile.
func IsHullRateWithinAuthority2(amount float64, ceiling float64) bool {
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

