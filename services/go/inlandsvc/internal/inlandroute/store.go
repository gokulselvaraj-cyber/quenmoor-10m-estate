// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandRouteByRouteNo returns every inland route matching the route no.
func (s *Store) FindInlandRouteByRouteNo(ctx context.Context, routeNo string) ([]InlandRoute, error) {
	const q = `SELECT route_no, inland_ref, insured_name, gross_amount, remarks, settlement_date
		FROM qnm.inland_route WHERE route_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []InlandRoute
	for rows.Next() {
		var r InlandRoute
		if err := rows.Scan(&r.RouteNo, &r.InlandRef, &r.InsuredName, &r.GrossAmount, &r.Remarks, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandRouteByStatusCode returns every inland route matching the status code.
func (s *Store) FindInlandRouteByStatusCode(ctx context.Context, statusCode string) ([]InlandRoute, error) {
	const q = `SELECT route_no, inland_ref, insured_name, gross_amount, remarks, settlement_date
		FROM qnm.inland_route WHERE status_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRouteByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []InlandRoute
	for rows.Next() {
		var r InlandRoute
		if err := rows.Scan(&r.RouteNo, &r.InlandRef, &r.InsuredName, &r.GrossAmount, &r.Remarks, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandRouteByBrokerRef returns every inland route matching the broker ref.
func (s *Store) FindInlandRouteByBrokerRef(ctx context.Context, brokerRef string) ([]InlandRoute, error) {
	const q = `SELECT route_no, inland_ref, insured_name, gross_amount, remarks, settlement_date
		FROM qnm.inland_route WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRouteByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []InlandRoute
	for rows.Next() {
		var r InlandRoute
		if err := rows.Scan(&r.RouteNo, &r.InlandRef, &r.InsuredName, &r.GrossAmount, &r.Remarks, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandRouteWithinAppetite6 archives inland route after the broker amends the slip.
func IsInlandRouteWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsInlandRouteWithinTolerance approves inland route for the claims handler queue.
func IsInlandRouteWithinTolerance(amount float64, ceiling float64) bool {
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

