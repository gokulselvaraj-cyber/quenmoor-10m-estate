// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetdepot

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea fleet depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetDepotByDepotNo returns every emea fleet depot matching the depot no.
func (s *Store) FindEmeaFleetDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaFleetDepot, error) {
	const q = `SELECT depot_no, fleet_ref, status_code, voyage_ref, quantity, gross_weight_kg
		FROM qnm.emea_fleet_depot WHERE depot_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetDepot
	for rows.Next() {
		var r EmeaFleetDepot
		if err := rows.Scan(&r.DepotNo, &r.FleetRef, &r.StatusCode, &r.VoyageRef, &r.Quantity, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetDepotByQuantity returns every emea fleet depot matching the quantity.
func (s *Store) FindEmeaFleetDepotByQuantity(ctx context.Context, quantity int) ([]EmeaFleetDepot, error) {
	const q = `SELECT depot_no, fleet_ref, status_code, voyage_ref, quantity, gross_weight_kg
		FROM qnm.emea_fleet_depot WHERE quantity = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetDepotByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetDepot
	for rows.Next() {
		var r EmeaFleetDepot
		if err := rows.Scan(&r.DepotNo, &r.FleetRef, &r.StatusCode, &r.VoyageRef, &r.Quantity, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetDepotByQuantity2 returns every emea fleet depot matching the quantity.
func (s *Store) FindEmeaFleetDepotByQuantity2(ctx context.Context, quantity int) ([]EmeaFleetDepot, error) {
	const q = `SELECT depot_no, fleet_ref, status_code, voyage_ref, quantity, gross_weight_kg
		FROM qnm.emea_fleet_depot WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetDepotByQuantity2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetDepot
	for rows.Next() {
		var r EmeaFleetDepot
		if err := rows.Scan(&r.DepotNo, &r.FleetRef, &r.StatusCode, &r.VoyageRef, &r.Quantity, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetDepotByContainerCount returns every emea fleet depot matching the container count.
func (s *Store) FindEmeaFleetDepotByContainerCount(ctx context.Context, containerCount int) ([]EmeaFleetDepot, error) {
	const q = `SELECT depot_no, fleet_ref, status_code, voyage_ref, quantity, gross_weight_kg
		FROM qnm.emea_fleet_depot WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetDepotByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetDepot
	for rows.Next() {
		var r EmeaFleetDepot
		if err := rows.Scan(&r.DepotNo, &r.FleetRef, &r.StatusCode, &r.VoyageRef, &r.Quantity, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

