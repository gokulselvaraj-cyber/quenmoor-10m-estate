// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetSalvageBySalvageNo returns every emea fleet salvage matching the salvage no.
func (s *Store) FindEmeaFleetSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaFleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, reserve_amount, cargo_class, voyage_ref, quantity
		FROM qnm.emea_fleet_salvage WHERE salvage_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSalvage
	for rows.Next() {
		var r EmeaFleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.ReserveAmount, &r.CargoClass, &r.VoyageRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetSalvageWithinAppetite4 reports on emea fleet salvage when the surveyor report arrives.
func IsEmeaFleetSalvageWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSalvageWithinLimit4 recalculates emea fleet salvage for the nightly close.
func IsEmeaFleetSalvageWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSalvageWithinAppetite5 recalculates emea fleet salvage when the surveyor report arrives.
func IsEmeaFleetSalvageWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSalvageWithinTolerance extracts emea fleet salvage after the broker amends the slip.
func IsEmeaFleetSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSalvageWithinLimit5 allocates emea fleet salvage for the nightly close.
func IsEmeaFleetSalvageWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaFleetSalvageByFleetRef returns every emea fleet salvage matching the fleet ref.
func (s *Store) FindEmeaFleetSalvageByFleetRef(ctx context.Context, fleetRef string) ([]EmeaFleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, reserve_amount, cargo_class, voyage_ref, quantity
		FROM qnm.emea_fleet_salvage WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSalvageByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSalvage
	for rows.Next() {
		var r EmeaFleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.ReserveAmount, &r.CargoClass, &r.VoyageRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetSalvageByCreatedTs returns every emea fleet salvage matching the created ts.
func (s *Store) FindEmeaFleetSalvageByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaFleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, reserve_amount, cargo_class, voyage_ref, quantity
		FROM qnm.emea_fleet_salvage WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSalvageByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSalvage
	for rows.Next() {
		var r EmeaFleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.ReserveAmount, &r.CargoClass, &r.VoyageRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

