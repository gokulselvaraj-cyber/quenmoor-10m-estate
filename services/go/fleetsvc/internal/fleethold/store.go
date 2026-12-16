// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleethold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetHoldByHoldNo returns every fleet hold matching the hold no.
func (s *Store) FindFleetHoldByHoldNo(ctx context.Context, holdNo string) ([]FleetHold, error) {
	const q = `SELECT hold_no, fleet_ref, tax_amount, lien_flag, cargo_class, treaty_ref
		FROM qnm.fleet_hold WHERE hold_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []FleetHold
	for rows.Next() {
		var r FleetHold
		if err := rows.Scan(&r.HoldNo, &r.FleetRef, &r.TaxAmount, &r.LienFlag, &r.CargoClass, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetHoldWithinTolerance6 re-rates fleet hold for the nightly close.
func IsFleetHoldWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindFleetHoldByFleetRef returns every fleet hold matching the fleet ref.
func (s *Store) FindFleetHoldByFleetRef(ctx context.Context, fleetRef string) ([]FleetHold, error) {
	const q = `SELECT hold_no, fleet_ref, tax_amount, lien_flag, cargo_class, treaty_ref
		FROM qnm.fleet_hold WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetHoldByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []FleetHold
	for rows.Next() {
		var r FleetHold
		if err := rows.Scan(&r.HoldNo, &r.FleetRef, &r.TaxAmount, &r.LienFlag, &r.CargoClass, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetHoldByFleetRef2 returns every fleet hold matching the fleet ref.
func (s *Store) FindFleetHoldByFleetRef2(ctx context.Context, fleetRef string) ([]FleetHold, error) {
	const q = `SELECT hold_no, fleet_ref, tax_amount, lien_flag, cargo_class, treaty_ref
		FROM qnm.fleet_hold WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetHoldByFleetRef2: %w", err)
	}
	defer rows.Close()
	var out []FleetHold
	for rows.Next() {
		var r FleetHold
		if err := rows.Scan(&r.HoldNo, &r.FleetRef, &r.TaxAmount, &r.LienFlag, &r.CargoClass, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetHoldByLienFlag returns every fleet hold matching the lien flag.
func (s *Store) FindFleetHoldByLienFlag(ctx context.Context, lienFlag bool) ([]FleetHold, error) {
	const q = `SELECT hold_no, fleet_ref, tax_amount, lien_flag, cargo_class, treaty_ref
		FROM qnm.fleet_hold WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetHoldByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetHold
	for rows.Next() {
		var r FleetHold
		if err := rows.Scan(&r.HoldNo, &r.FleetRef, &r.TaxAmount, &r.LienFlag, &r.CargoClass, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetHoldWithinLimit reconciles fleet hold for sanction screening.
func IsFleetHoldWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetHoldWithinAppetite3 archives fleet hold after the broker amends the slip.
func IsFleetHoldWithinAppetite3(amount float64, ceiling float64) bool {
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

