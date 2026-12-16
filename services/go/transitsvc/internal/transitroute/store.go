// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitRouteByRouteNo returns every transit route matching the route no.
func (s *Store) FindTransitRouteByRouteNo(ctx context.Context, routeNo string) ([]TransitRoute, error) {
	const q = `SELECT route_no, transit_ref, rate_pct, broker_ref, priority, line_count
		FROM qnm.transit_route WHERE route_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []TransitRoute
	for rows.Next() {
		var r TransitRoute
		if err := rows.Scan(&r.RouteNo, &r.TransitRef, &r.RatePct, &r.BrokerRef, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRouteByTransitRef returns every transit route matching the transit ref.
func (s *Store) FindTransitRouteByTransitRef(ctx context.Context, transitRef string) ([]TransitRoute, error) {
	const q = `SELECT route_no, transit_ref, rate_pct, broker_ref, priority, line_count
		FROM qnm.transit_route WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRouteByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitRoute
	for rows.Next() {
		var r TransitRoute
		if err := rows.Scan(&r.RouteNo, &r.TransitRef, &r.RatePct, &r.BrokerRef, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitRouteWithinTolerance5 reconciles transit route for the nightly close.
func IsTransitRouteWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindTransitRouteByBrokerRef returns every transit route matching the broker ref.
func (s *Store) FindTransitRouteByBrokerRef(ctx context.Context, brokerRef string) ([]TransitRoute, error) {
	const q = `SELECT route_no, transit_ref, rate_pct, broker_ref, priority, line_count
		FROM qnm.transit_route WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRouteByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []TransitRoute
	for rows.Next() {
		var r TransitRoute
		if err := rows.Scan(&r.RouteNo, &r.TransitRef, &r.RatePct, &r.BrokerRef, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

