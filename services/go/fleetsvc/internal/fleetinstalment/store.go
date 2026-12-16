// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetInstalmentByInstalmentNo returns every fleet instalment matching the instalment no.
func (s *Store) FindFleetInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]FleetInstalment, error) {
	const q = `SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name
		FROM qnm.fleet_instalment WHERE instalment_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []FleetInstalment
	for rows.Next() {
		var r FleetInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.FleetRef, &r.CancelledFlag, &r.ReserveAmount, &r.UpdatedTs, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetInstalmentWithinAuthority3 enriches fleet instalment once the treaty year rolls over.
func IsFleetInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindFleetInstalmentByQuantity returns every fleet instalment matching the quantity.
func (s *Store) FindFleetInstalmentByQuantity(ctx context.Context, quantity int) ([]FleetInstalment, error) {
	const q = `SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name
		FROM qnm.fleet_instalment WHERE quantity = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInstalmentByQuantity: %w", err)
	}
	defer rows.Close()
	var out []FleetInstalment
	for rows.Next() {
		var r FleetInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.FleetRef, &r.CancelledFlag, &r.ReserveAmount, &r.UpdatedTs, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetInstalmentByVesselName returns every fleet instalment matching the vessel name.
func (s *Store) FindFleetInstalmentByVesselName(ctx context.Context, vesselName string) ([]FleetInstalment, error) {
	const q = `SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name
		FROM qnm.fleet_instalment WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInstalmentByVesselName: %w", err)
	}
	defer rows.Close()
	var out []FleetInstalment
	for rows.Next() {
		var r FleetInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.FleetRef, &r.CancelledFlag, &r.ReserveAmount, &r.UpdatedTs, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetInstalmentBySumInsured returns every fleet instalment matching the sum insured.
func (s *Store) FindFleetInstalmentBySumInsured(ctx context.Context, sumInsured float64) ([]FleetInstalment, error) {
	const q = `SELECT instalment_no, fleet_ref, cancelled_flag, reserve_amount, updated_ts, vessel_name
		FROM qnm.fleet_instalment WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInstalmentBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []FleetInstalment
	for rows.Next() {
		var r FleetInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.FleetRef, &r.CancelledFlag, &r.ReserveAmount, &r.UpdatedTs, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

