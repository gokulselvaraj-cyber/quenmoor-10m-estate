// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetContainerByContainerNo returns every fleet container matching the container no.
func (s *Store) FindFleetContainerByContainerNo(ctx context.Context, containerNo string) ([]FleetContainer, error) {
	const q = `SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading
		FROM qnm.fleet_container WHERE container_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []FleetContainer
	for rows.Next() {
		var r FleetContainer
		if err := rows.Scan(&r.ContainerNo, &r.FleetRef, &r.ContainerCount, &r.VesselName, &r.CurrencyCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetContainerWithinAuthority4 enriches fleet container before it reaches the ledger.
func IsFleetContainerWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetContainerWithinAuthority5 screens fleet container before it reaches the ledger.
func IsFleetContainerWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsFleetContainerWithinAppetite posts fleet container when the surveyor report arrives.
func IsFleetContainerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetContainerWithinLimit3 enriches fleet container for the quarter-end accrual.
func IsFleetContainerWithinLimit3(amount float64, ceiling float64) bool {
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

// FindFleetContainerByContainerCount returns every fleet container matching the container count.
func (s *Store) FindFleetContainerByContainerCount(ctx context.Context, containerCount int) ([]FleetContainer, error) {
	const q = `SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading
		FROM qnm.fleet_container WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetContainerByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []FleetContainer
	for rows.Next() {
		var r FleetContainer
		if err := rows.Scan(&r.ContainerNo, &r.FleetRef, &r.ContainerCount, &r.VesselName, &r.CurrencyCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetContainerByVesselName returns every fleet container matching the vessel name.
func (s *Store) FindFleetContainerByVesselName(ctx context.Context, vesselName string) ([]FleetContainer, error) {
	const q = `SELECT container_no, fleet_ref, container_count, vessel_name, currency_code, port_of_loading
		FROM qnm.fleet_container WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetContainerByVesselName: %w", err)
	}
	defer rows.Close()
	var out []FleetContainer
	for rows.Next() {
		var r FleetContainer
		if err := rows.Scan(&r.ContainerNo, &r.FleetRef, &r.ContainerCount, &r.VesselName, &r.CurrencyCode, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

