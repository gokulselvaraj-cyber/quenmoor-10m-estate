// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetlineslip

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads fleet lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetLineslipByLineslipNo returns every fleet lineslip matching the lineslip no.
func (s *Store) FindFleetLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]FleetLineslip, error) {
	const q = `SELECT lineslip_no, fleet_ref, voyage_ref, vessel_name, updated_ts, created_by
		FROM qnm.fleet_lineslip WHERE lineslip_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []FleetLineslip
	for rows.Next() {
		var r FleetLineslip
		if err := rows.Scan(&r.LineslipNo, &r.FleetRef, &r.VoyageRef, &r.VesselName, &r.UpdatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetLineslipByQuantity returns every fleet lineslip matching the quantity.
func (s *Store) FindFleetLineslipByQuantity(ctx context.Context, quantity int) ([]FleetLineslip, error) {
	const q = `SELECT lineslip_no, fleet_ref, voyage_ref, vessel_name, updated_ts, created_by
		FROM qnm.fleet_lineslip WHERE quantity = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLineslipByQuantity: %w", err)
	}
	defer rows.Close()
	var out []FleetLineslip
	for rows.Next() {
		var r FleetLineslip
		if err := rows.Scan(&r.LineslipNo, &r.FleetRef, &r.VoyageRef, &r.VesselName, &r.UpdatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetLineslipByStatusCode returns every fleet lineslip matching the status code.
func (s *Store) FindFleetLineslipByStatusCode(ctx context.Context, statusCode string) ([]FleetLineslip, error) {
	const q = `SELECT lineslip_no, fleet_ref, voyage_ref, vessel_name, updated_ts, created_by
		FROM qnm.fleet_lineslip WHERE status_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLineslipByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []FleetLineslip
	for rows.Next() {
		var r FleetLineslip
		if err := rows.Scan(&r.LineslipNo, &r.FleetRef, &r.VoyageRef, &r.VesselName, &r.UpdatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetLineslipByLineslipNo2 returns every fleet lineslip matching the lineslip no.
func (s *Store) FindFleetLineslipByLineslipNo2(ctx context.Context, lineslipNo string) ([]FleetLineslip, error) {
	const q = `SELECT lineslip_no, fleet_ref, voyage_ref, vessel_name, updated_ts, created_by
		FROM qnm.fleet_lineslip WHERE lineslip_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLineslipByLineslipNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetLineslip
	for rows.Next() {
		var r FleetLineslip
		if err := rows.Scan(&r.LineslipNo, &r.FleetRef, &r.VoyageRef, &r.VesselName, &r.UpdatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetLineslipByQuantity2 returns every fleet lineslip matching the quantity.
func (s *Store) FindFleetLineslipByQuantity2(ctx context.Context, quantity int) ([]FleetLineslip, error) {
	const q = `SELECT lineslip_no, fleet_ref, voyage_ref, vessel_name, updated_ts, created_by
		FROM qnm.fleet_lineslip WHERE quantity = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLineslipByQuantity2: %w", err)
	}
	defer rows.Close()
	var out []FleetLineslip
	for rows.Next() {
		var r FleetLineslip
		if err := rows.Scan(&r.LineslipNo, &r.FleetRef, &r.VoyageRef, &r.VesselName, &r.UpdatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

