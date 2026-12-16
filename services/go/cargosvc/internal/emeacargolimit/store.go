// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargolimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoLimitByLimitNo returns every emea cargo limit matching the limit no.
func (s *Store) FindEmeaCargoLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaCargoLimit, error) {
	const q = `SELECT limit_no, cargo_ref, container_count, gross_weight_kg, sum_insured, quantity
		FROM qnm.emea_cargo_limit WHERE limit_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoLimit
	for rows.Next() {
		var r EmeaCargoLimit
		if err := rows.Scan(&r.LimitNo, &r.CargoRef, &r.ContainerCount, &r.GrossWeightKg, &r.SumInsured, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoLimitWithinTolerance4 reports on emea cargo limit when the vessel changes flag.
func IsEmeaCargoLimitWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaCargoLimitByNetAmount returns every emea cargo limit matching the net amount.
func (s *Store) FindEmeaCargoLimitByNetAmount(ctx context.Context, netAmount float64) ([]EmeaCargoLimit, error) {
	const q = `SELECT limit_no, cargo_ref, container_count, gross_weight_kg, sum_insured, quantity
		FROM qnm.emea_cargo_limit WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoLimitByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoLimit
	for rows.Next() {
		var r EmeaCargoLimit
		if err := rows.Scan(&r.LimitNo, &r.CargoRef, &r.ContainerCount, &r.GrossWeightKg, &r.SumInsured, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoLimitByCargoRef returns every emea cargo limit matching the cargo ref.
func (s *Store) FindEmeaCargoLimitByCargoRef(ctx context.Context, cargoRef string) ([]EmeaCargoLimit, error) {
	const q = `SELECT limit_no, cargo_ref, container_count, gross_weight_kg, sum_insured, quantity
		FROM qnm.emea_cargo_limit WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoLimitByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoLimit
	for rows.Next() {
		var r EmeaCargoLimit
		if err := rows.Scan(&r.LimitNo, &r.CargoRef, &r.ContainerCount, &r.GrossWeightKg, &r.SumInsured, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoLimitWithinTolerance5 recalculates emea cargo limit for the nightly close.
func IsEmeaCargoLimitWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLimitWithinLimit4 recalculates emea cargo limit for the quarter-end accrual.
func IsEmeaCargoLimitWithinLimit4(amount float64, ceiling float64) bool {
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

