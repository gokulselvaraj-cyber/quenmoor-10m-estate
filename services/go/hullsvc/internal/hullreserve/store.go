// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullreserve

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads hull reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullReserveByReserveNo returns every hull reserve matching the reserve no.
func (s *Store) FindHullReserveByReserveNo(ctx context.Context, reserveNo string) ([]HullReserve, error) {
	const q = `SELECT reserve_no, hull_ref, treaty_ref, port_of_discharge, vessel_name, priority
		FROM qnm.hull_reserve WHERE reserve_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []HullReserve
	for rows.Next() {
		var r HullReserve
		if err := rows.Scan(&r.ReserveNo, &r.HullRef, &r.TreatyRef, &r.PortOfDischarge, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullReserveByVesselName returns every hull reserve matching the vessel name.
func (s *Store) FindHullReserveByVesselName(ctx context.Context, vesselName string) ([]HullReserve, error) {
	const q = `SELECT reserve_no, hull_ref, treaty_ref, port_of_discharge, vessel_name, priority
		FROM qnm.hull_reserve WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindHullReserveByVesselName: %w", err)
	}
	defer rows.Close()
	var out []HullReserve
	for rows.Next() {
		var r HullReserve
		if err := rows.Scan(&r.ReserveNo, &r.HullRef, &r.TreatyRef, &r.PortOfDischarge, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

