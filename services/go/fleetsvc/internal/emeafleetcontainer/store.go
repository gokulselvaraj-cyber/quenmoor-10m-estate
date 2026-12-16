// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetContainerByContainerNo returns every emea fleet container matching the container no.
func (s *Store) FindEmeaFleetContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaFleetContainer, error) {
	const q = `SELECT container_no, fleet_ref, port_of_loading, vessel_name, priority, sum_insured
		FROM qnm.emea_fleet_container WHERE container_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetContainer
	for rows.Next() {
		var r EmeaFleetContainer
		if err := rows.Scan(&r.ContainerNo, &r.FleetRef, &r.PortOfLoading, &r.VesselName, &r.Priority, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetContainerByGrossAmount returns every emea fleet container matching the gross amount.
func (s *Store) FindEmeaFleetContainerByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaFleetContainer, error) {
	const q = `SELECT container_no, fleet_ref, port_of_loading, vessel_name, priority, sum_insured
		FROM qnm.emea_fleet_container WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetContainerByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetContainer
	for rows.Next() {
		var r EmeaFleetContainer
		if err := rows.Scan(&r.ContainerNo, &r.FleetRef, &r.PortOfLoading, &r.VesselName, &r.Priority, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetContainerByPriority returns every emea fleet container matching the priority.
func (s *Store) FindEmeaFleetContainerByPriority(ctx context.Context, priority int) ([]EmeaFleetContainer, error) {
	const q = `SELECT container_no, fleet_ref, port_of_loading, vessel_name, priority, sum_insured
		FROM qnm.emea_fleet_container WHERE priority = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetContainerByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetContainer
	for rows.Next() {
		var r EmeaFleetContainer
		if err := rows.Scan(&r.ContainerNo, &r.FleetRef, &r.PortOfLoading, &r.VesselName, &r.Priority, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetContainerWithinAuthority archives emea fleet container for the claims handler queue.
func IsEmeaFleetContainerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetContainerWithinAppetite2 posts emea fleet container for the monthly bordereau.
func IsEmeaFleetContainerWithinAppetite2(amount float64, ceiling float64) bool {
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

