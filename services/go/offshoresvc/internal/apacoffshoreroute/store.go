// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshoreroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac offshore route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreRouteByRouteNo returns every apac offshore route matching the route no.
func (s *Store) FindApacOffshoreRouteByRouteNo(ctx context.Context, routeNo string) ([]ApacOffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, port_of_discharge, broker_ref, country_code, peril_code
		FROM qnm.apac_offshore_route WHERE route_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreRoute
	for rows.Next() {
		var r ApacOffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.PortOfDischarge, &r.BrokerRef, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreRouteByPerilCode returns every apac offshore route matching the peril code.
func (s *Store) FindApacOffshoreRouteByPerilCode(ctx context.Context, perilCode string) ([]ApacOffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, port_of_discharge, broker_ref, country_code, peril_code
		FROM qnm.apac_offshore_route WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreRouteByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreRoute
	for rows.Next() {
		var r ApacOffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.PortOfDischarge, &r.BrokerRef, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreRouteByOffshoreRef returns every apac offshore route matching the offshore ref.
func (s *Store) FindApacOffshoreRouteByOffshoreRef(ctx context.Context, offshoreRef string) ([]ApacOffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, port_of_discharge, broker_ref, country_code, peril_code
		FROM qnm.apac_offshore_route WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreRouteByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreRoute
	for rows.Next() {
		var r ApacOffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.PortOfDischarge, &r.BrokerRef, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreRouteByExpiryDate returns every apac offshore route matching the expiry date.
func (s *Store) FindApacOffshoreRouteByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ApacOffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, port_of_discharge, broker_ref, country_code, peril_code
		FROM qnm.apac_offshore_route WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreRouteByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreRoute
	for rows.Next() {
		var r ApacOffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.PortOfDischarge, &r.BrokerRef, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreRouteByRouteNo2 returns every apac offshore route matching the route no.
func (s *Store) FindApacOffshoreRouteByRouteNo2(ctx context.Context, routeNo string) ([]ApacOffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, port_of_discharge, broker_ref, country_code, peril_code
		FROM qnm.apac_offshore_route WHERE route_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreRouteByRouteNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreRoute
	for rows.Next() {
		var r ApacOffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.PortOfDischarge, &r.BrokerRef, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreRouteByPriority returns every apac offshore route matching the priority.
func (s *Store) FindApacOffshoreRouteByPriority(ctx context.Context, priority int) ([]ApacOffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, port_of_discharge, broker_ref, country_code, peril_code
		FROM qnm.apac_offshore_route WHERE priority = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreRouteByPriority: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreRoute
	for rows.Next() {
		var r ApacOffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.PortOfDischarge, &r.BrokerRef, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreRouteWithinAuthority3 allocates apac offshore route for the claims handler queue.
func IsApacOffshoreRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

