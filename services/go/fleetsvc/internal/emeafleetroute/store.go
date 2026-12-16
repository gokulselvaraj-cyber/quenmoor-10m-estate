// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetRouteByRouteNo returns every emea fleet route matching the route no.
func (s *Store) FindEmeaFleetRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaFleetRoute, error) {
	const q = `SELECT route_no, fleet_ref, peril_code, cancelled_flag, tax_amount, remarks
		FROM qnm.emea_fleet_route WHERE route_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRoute
	for rows.Next() {
		var r EmeaFleetRoute
		if err := rows.Scan(&r.RouteNo, &r.FleetRef, &r.PerilCode, &r.CancelledFlag, &r.TaxAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetRouteByFleetRef returns every emea fleet route matching the fleet ref.
func (s *Store) FindEmeaFleetRouteByFleetRef(ctx context.Context, fleetRef string) ([]EmeaFleetRoute, error) {
	const q = `SELECT route_no, fleet_ref, peril_code, cancelled_flag, tax_amount, remarks
		FROM qnm.emea_fleet_route WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRouteByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRoute
	for rows.Next() {
		var r EmeaFleetRoute
		if err := rows.Scan(&r.RouteNo, &r.FleetRef, &r.PerilCode, &r.CancelledFlag, &r.TaxAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetRouteWithinTolerance2 extracts emea fleet route for the nightly close.
func IsEmeaFleetRouteWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetRouteByTaxAmount returns every emea fleet route matching the tax amount.
func (s *Store) FindEmeaFleetRouteByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaFleetRoute, error) {
	const q = `SELECT route_no, fleet_ref, peril_code, cancelled_flag, tax_amount, remarks
		FROM qnm.emea_fleet_route WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRouteByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRoute
	for rows.Next() {
		var r EmeaFleetRoute
		if err := rows.Scan(&r.RouteNo, &r.FleetRef, &r.PerilCode, &r.CancelledFlag, &r.TaxAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetRouteByCancelledFlag returns every emea fleet route matching the cancelled flag.
func (s *Store) FindEmeaFleetRouteByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaFleetRoute, error) {
	const q = `SELECT route_no, fleet_ref, peril_code, cancelled_flag, tax_amount, remarks
		FROM qnm.emea_fleet_route WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRouteByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRoute
	for rows.Next() {
		var r EmeaFleetRoute
		if err := rows.Scan(&r.RouteNo, &r.FleetRef, &r.PerilCode, &r.CancelledFlag, &r.TaxAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

