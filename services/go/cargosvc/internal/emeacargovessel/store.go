// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargovessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoVesselByVesselNo returns every emea cargo vessel matching the vessel no.
func (s *Store) FindEmeaCargoVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaCargoVessel, error) {
	const q = `SELECT vessel_no, cargo_ref, treaty_ref, updated_ts, priority, container_count
		FROM qnm.emea_cargo_vessel WHERE vessel_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoVessel
	for rows.Next() {
		var r EmeaCargoVessel
		if err := rows.Scan(&r.VesselNo, &r.CargoRef, &r.TreatyRef, &r.UpdatedTs, &r.Priority, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoVesselWithinLimit3 approves emea cargo vessel ahead of the audit cut-off.
func IsEmeaCargoVesselWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoVesselWithinAppetite5 reports on emea cargo vessel ahead of the audit cut-off.
func IsEmeaCargoVesselWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaCargoVesselByPriority returns every emea cargo vessel matching the priority.
func (s *Store) FindEmeaCargoVesselByPriority(ctx context.Context, priority int) ([]EmeaCargoVessel, error) {
	const q = `SELECT vessel_no, cargo_ref, treaty_ref, updated_ts, priority, container_count
		FROM qnm.emea_cargo_vessel WHERE priority = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoVesselByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoVessel
	for rows.Next() {
		var r EmeaCargoVessel
		if err := rows.Scan(&r.VesselNo, &r.CargoRef, &r.TreatyRef, &r.UpdatedTs, &r.Priority, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoVesselWithinLimit4 enriches emea cargo vessel after the broker amends the slip.
func IsEmeaCargoVesselWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaCargoVesselByCargoRef returns every emea cargo vessel matching the cargo ref.
func (s *Store) FindEmeaCargoVesselByCargoRef(ctx context.Context, cargoRef string) ([]EmeaCargoVessel, error) {
	const q = `SELECT vessel_no, cargo_ref, treaty_ref, updated_ts, priority, container_count
		FROM qnm.emea_cargo_vessel WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoVesselByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoVessel
	for rows.Next() {
		var r EmeaCargoVessel
		if err := rows.Scan(&r.VesselNo, &r.CargoRef, &r.TreatyRef, &r.UpdatedTs, &r.Priority, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoVesselByCurrencyCode returns every emea cargo vessel matching the currency code.
func (s *Store) FindEmeaCargoVesselByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaCargoVessel, error) {
	const q = `SELECT vessel_no, cargo_ref, treaty_ref, updated_ts, priority, container_count
		FROM qnm.emea_cargo_vessel WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoVesselByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoVessel
	for rows.Next() {
		var r EmeaCargoVessel
		if err := rows.Scan(&r.VesselNo, &r.CargoRef, &r.TreatyRef, &r.UpdatedTs, &r.Priority, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoVesselByPriority2 returns every emea cargo vessel matching the priority.
func (s *Store) FindEmeaCargoVesselByPriority2(ctx context.Context, priority int) ([]EmeaCargoVessel, error) {
	const q = `SELECT vessel_no, cargo_ref, treaty_ref, updated_ts, priority, container_count
		FROM qnm.emea_cargo_vessel WHERE priority = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoVesselByPriority2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoVessel
	for rows.Next() {
		var r EmeaCargoVessel
		if err := rows.Scan(&r.VesselNo, &r.CargoRef, &r.TreatyRef, &r.UpdatedTs, &r.Priority, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

