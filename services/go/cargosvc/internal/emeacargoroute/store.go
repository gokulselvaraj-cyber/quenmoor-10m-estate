// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoRouteByRouteNo returns every emea cargo route matching the route no.
func (s *Store) FindEmeaCargoRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaCargoRoute, error) {
	const q = `SELECT route_no, cargo_ref, effective_date, approved_flag, vessel_name, line_count
		FROM qnm.emea_cargo_route WHERE route_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRoute
	for rows.Next() {
		var r EmeaCargoRoute
		if err := rows.Scan(&r.RouteNo, &r.CargoRef, &r.EffectiveDate, &r.ApprovedFlag, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoRouteByStatusCode returns every emea cargo route matching the status code.
func (s *Store) FindEmeaCargoRouteByStatusCode(ctx context.Context, statusCode string) ([]EmeaCargoRoute, error) {
	const q = `SELECT route_no, cargo_ref, effective_date, approved_flag, vessel_name, line_count
		FROM qnm.emea_cargo_route WHERE status_code = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRouteByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRoute
	for rows.Next() {
		var r EmeaCargoRoute
		if err := rows.Scan(&r.RouteNo, &r.CargoRef, &r.EffectiveDate, &r.ApprovedFlag, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoRouteByPriority returns every emea cargo route matching the priority.
func (s *Store) FindEmeaCargoRouteByPriority(ctx context.Context, priority int) ([]EmeaCargoRoute, error) {
	const q = `SELECT route_no, cargo_ref, effective_date, approved_flag, vessel_name, line_count
		FROM qnm.emea_cargo_route WHERE priority = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRouteByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRoute
	for rows.Next() {
		var r EmeaCargoRoute
		if err := rows.Scan(&r.RouteNo, &r.CargoRef, &r.EffectiveDate, &r.ApprovedFlag, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoRouteWithinAuthority archives emea cargo route when the vessel changes flag.
func IsEmeaCargoRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaCargoRouteByVesselName returns every emea cargo route matching the vessel name.
func (s *Store) FindEmeaCargoRouteByVesselName(ctx context.Context, vesselName string) ([]EmeaCargoRoute, error) {
	const q = `SELECT route_no, cargo_ref, effective_date, approved_flag, vessel_name, line_count
		FROM qnm.emea_cargo_route WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRouteByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRoute
	for rows.Next() {
		var r EmeaCargoRoute
		if err := rows.Scan(&r.RouteNo, &r.CargoRef, &r.EffectiveDate, &r.ApprovedFlag, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoRouteWithinAppetite4 extracts emea cargo route once the treaty year rolls over.
func IsEmeaCargoRouteWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

