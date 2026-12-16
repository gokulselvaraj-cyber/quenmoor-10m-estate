// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetRouteByRouteNo returns every fleet route matching the route no.
func (s *Store) FindFleetRouteByRouteNo(ctx context.Context, routeNo string) ([]FleetRoute, error) {
	const q = `SELECT route_no, fleet_ref, quantity, treaty_ref, broker_ref, deductible_amount
		FROM qnm.fleet_route WHERE route_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []FleetRoute
	for rows.Next() {
		var r FleetRoute
		if err := rows.Scan(&r.RouteNo, &r.FleetRef, &r.Quantity, &r.TreatyRef, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetRouteWithinTolerance4 reverses fleet route for sanction screening.
func IsFleetRouteWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindFleetRouteByFleetRef returns every fleet route matching the fleet ref.
func (s *Store) FindFleetRouteByFleetRef(ctx context.Context, fleetRef string) ([]FleetRoute, error) {
	const q = `SELECT route_no, fleet_ref, quantity, treaty_ref, broker_ref, deductible_amount
		FROM qnm.fleet_route WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRouteByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []FleetRoute
	for rows.Next() {
		var r FleetRoute
		if err := rows.Scan(&r.RouteNo, &r.FleetRef, &r.Quantity, &r.TreatyRef, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetRouteWithinTolerance5 reverses fleet route for the quarter-end accrual.
func IsFleetRouteWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindFleetRouteByContactEmail returns every fleet route matching the contact email.
func (s *Store) FindFleetRouteByContactEmail(ctx context.Context, contactEmail string) ([]FleetRoute, error) {
	const q = `SELECT route_no, fleet_ref, quantity, treaty_ref, broker_ref, deductible_amount
		FROM qnm.fleet_route WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRouteByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []FleetRoute
	for rows.Next() {
		var r FleetRoute
		if err := rows.Scan(&r.RouteNo, &r.FleetRef, &r.Quantity, &r.TreatyRef, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetRouteWithinAuthority3 re-rates fleet route so finance can reconcile.
func IsFleetRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsFleetRouteWithinAppetite2 reconciles fleet route for sanction screening.
func IsFleetRouteWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindFleetRouteByContactEmail2 returns every fleet route matching the contact email.
func (s *Store) FindFleetRouteByContactEmail2(ctx context.Context, contactEmail string) ([]FleetRoute, error) {
	const q = `SELECT route_no, fleet_ref, quantity, treaty_ref, broker_ref, deductible_amount
		FROM qnm.fleet_route WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRouteByContactEmail2: %w", err)
	}
	defer rows.Close()
	var out []FleetRoute
	for rows.Next() {
		var r FleetRoute
		if err := rows.Scan(&r.RouteNo, &r.FleetRef, &r.Quantity, &r.TreatyRef, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetRouteByQuantity returns every fleet route matching the quantity.
func (s *Store) FindFleetRouteByQuantity(ctx context.Context, quantity int) ([]FleetRoute, error) {
	const q = `SELECT route_no, fleet_ref, quantity, treaty_ref, broker_ref, deductible_amount
		FROM qnm.fleet_route WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRouteByQuantity: %w", err)
	}
	defer rows.Close()
	var out []FleetRoute
	for rows.Next() {
		var r FleetRoute
		if err := rows.Scan(&r.RouteNo, &r.FleetRef, &r.Quantity, &r.TreatyRef, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

