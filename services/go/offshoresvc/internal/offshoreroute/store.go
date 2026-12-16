// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreRouteByRouteNo returns every offshore route matching the route no.
func (s *Store) FindOffshoreRouteByRouteNo(ctx context.Context, routeNo string) ([]OffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, deductible_amount, lien_flag, net_amount, gross_weight_kg
		FROM qnm.offshore_route WHERE route_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRoute
	for rows.Next() {
		var r OffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.DeductibleAmount, &r.LienFlag, &r.NetAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreRouteWithinAppetite reports on offshore route when the vessel changes flag.
func IsOffshoreRouteWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindOffshoreRouteByOffshoreRef returns every offshore route matching the offshore ref.
func (s *Store) FindOffshoreRouteByOffshoreRef(ctx context.Context, offshoreRef string) ([]OffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, deductible_amount, lien_flag, net_amount, gross_weight_kg
		FROM qnm.offshore_route WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRouteByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRoute
	for rows.Next() {
		var r OffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.DeductibleAmount, &r.LienFlag, &r.NetAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreRouteWithinTolerance2 reverses offshore route for the nightly close.
func IsOffshoreRouteWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindOffshoreRouteByLineCount returns every offshore route matching the line count.
func (s *Store) FindOffshoreRouteByLineCount(ctx context.Context, lineCount int) ([]OffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, deductible_amount, lien_flag, net_amount, gross_weight_kg
		FROM qnm.offshore_route WHERE line_count = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRouteByLineCount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRoute
	for rows.Next() {
		var r OffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.DeductibleAmount, &r.LienFlag, &r.NetAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreRouteByCurrencyCode returns every offshore route matching the currency code.
func (s *Store) FindOffshoreRouteByCurrencyCode(ctx context.Context, currencyCode string) ([]OffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, deductible_amount, lien_flag, net_amount, gross_weight_kg
		FROM qnm.offshore_route WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRouteByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRoute
	for rows.Next() {
		var r OffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.DeductibleAmount, &r.LienFlag, &r.NetAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

