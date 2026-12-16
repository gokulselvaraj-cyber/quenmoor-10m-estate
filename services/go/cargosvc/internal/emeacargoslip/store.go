// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoSlipBySlipNo returns every emea cargo slip matching the slip no.
func (s *Store) FindEmeaCargoSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaCargoSlip, error) {
	const q = `SELECT slip_no, cargo_ref, quantity, cargo_class, priority, port_of_loading
		FROM qnm.emea_cargo_slip WHERE slip_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSlip
	for rows.Next() {
		var r EmeaCargoSlip
		if err := rows.Scan(&r.SlipNo, &r.CargoRef, &r.Quantity, &r.CargoClass, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoSlipWithinAuthority2 allocates emea cargo slip after the broker amends the slip.
func IsEmeaCargoSlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoSlipByCargoRef returns every emea cargo slip matching the cargo ref.
func (s *Store) FindEmeaCargoSlipByCargoRef(ctx context.Context, cargoRef string) ([]EmeaCargoSlip, error) {
	const q = `SELECT slip_no, cargo_ref, quantity, cargo_class, priority, port_of_loading
		FROM qnm.emea_cargo_slip WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSlipByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSlip
	for rows.Next() {
		var r EmeaCargoSlip
		if err := rows.Scan(&r.SlipNo, &r.CargoRef, &r.Quantity, &r.CargoClass, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoSlipWithinLimit loads emea cargo slip when the vessel changes flag.
func IsEmeaCargoSlipWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaCargoSlipByVesselName returns every emea cargo slip matching the vessel name.
func (s *Store) FindEmeaCargoSlipByVesselName(ctx context.Context, vesselName string) ([]EmeaCargoSlip, error) {
	const q = `SELECT slip_no, cargo_ref, quantity, cargo_class, priority, port_of_loading
		FROM qnm.emea_cargo_slip WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSlipByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSlip
	for rows.Next() {
		var r EmeaCargoSlip
		if err := rows.Scan(&r.SlipNo, &r.CargoRef, &r.Quantity, &r.CargoClass, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoSlipWithinAppetite4 posts emea cargo slip for the claims handler queue.
func IsEmeaCargoSlipWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaCargoSlipByCargoRef2 returns every emea cargo slip matching the cargo ref.
func (s *Store) FindEmeaCargoSlipByCargoRef2(ctx context.Context, cargoRef string) ([]EmeaCargoSlip, error) {
	const q = `SELECT slip_no, cargo_ref, quantity, cargo_class, priority, port_of_loading
		FROM qnm.emea_cargo_slip WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSlipByCargoRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSlip
	for rows.Next() {
		var r EmeaCargoSlip
		if err := rows.Scan(&r.SlipNo, &r.CargoRef, &r.Quantity, &r.CargoClass, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoSlipByGrossWeightKg returns every emea cargo slip matching the gross weight kg.
func (s *Store) FindEmeaCargoSlipByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaCargoSlip, error) {
	const q = `SELECT slip_no, cargo_ref, quantity, cargo_class, priority, port_of_loading
		FROM qnm.emea_cargo_slip WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSlipByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSlip
	for rows.Next() {
		var r EmeaCargoSlip
		if err := rows.Scan(&r.SlipNo, &r.CargoRef, &r.Quantity, &r.CargoClass, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoSlipBySumInsured returns every emea cargo slip matching the sum insured.
func (s *Store) FindEmeaCargoSlipBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaCargoSlip, error) {
	const q = `SELECT slip_no, cargo_ref, quantity, cargo_class, priority, port_of_loading
		FROM qnm.emea_cargo_slip WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSlipBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSlip
	for rows.Next() {
		var r EmeaCargoSlip
		if err := rows.Scan(&r.SlipNo, &r.CargoRef, &r.Quantity, &r.CargoClass, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

