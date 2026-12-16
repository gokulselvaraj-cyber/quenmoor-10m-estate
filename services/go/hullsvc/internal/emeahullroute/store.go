// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullRouteByRouteNo returns every emea hull route matching the route no.
func (s *Store) FindEmeaHullRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaHullRoute, error) {
	const q = `SELECT route_no, hull_ref, gross_amount, container_count, remarks, country_code
		FROM qnm.emea_hull_route WHERE route_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRoute
	for rows.Next() {
		var r EmeaHullRoute
		if err := rows.Scan(&r.RouteNo, &r.HullRef, &r.GrossAmount, &r.ContainerCount, &r.Remarks, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullRouteByHullRef returns every emea hull route matching the hull ref.
func (s *Store) FindEmeaHullRouteByHullRef(ctx context.Context, hullRef string) ([]EmeaHullRoute, error) {
	const q = `SELECT route_no, hull_ref, gross_amount, container_count, remarks, country_code
		FROM qnm.emea_hull_route WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRouteByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRoute
	for rows.Next() {
		var r EmeaHullRoute
		if err := rows.Scan(&r.RouteNo, &r.HullRef, &r.GrossAmount, &r.ContainerCount, &r.Remarks, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullRouteByInsuredName returns every emea hull route matching the insured name.
func (s *Store) FindEmeaHullRouteByInsuredName(ctx context.Context, insuredName string) ([]EmeaHullRoute, error) {
	const q = `SELECT route_no, hull_ref, gross_amount, container_count, remarks, country_code
		FROM qnm.emea_hull_route WHERE insured_name = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRouteByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRoute
	for rows.Next() {
		var r EmeaHullRoute
		if err := rows.Scan(&r.RouteNo, &r.HullRef, &r.GrossAmount, &r.ContainerCount, &r.Remarks, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRouteWithinTolerance5 posts emea hull route before it reaches the ledger.
func IsEmeaHullRouteWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullRouteWithinLimit2 allocates emea hull route after the broker amends the slip.
func IsEmeaHullRouteWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullRouteWithinLimit3 allocates emea hull route when the surveyor report arrives.
func IsEmeaHullRouteWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullRouteWithinTolerance6 validates emea hull route once the treaty year rolls over.
func IsEmeaHullRouteWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullRouteWithinAppetite2 enriches emea hull route when the surveyor report arrives.
func IsEmeaHullRouteWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaHullRouteByCurrencyCode returns every emea hull route matching the currency code.
func (s *Store) FindEmeaHullRouteByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaHullRoute, error) {
	const q = `SELECT route_no, hull_ref, gross_amount, container_count, remarks, country_code
		FROM qnm.emea_hull_route WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRouteByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRoute
	for rows.Next() {
		var r EmeaHullRoute
		if err := rows.Scan(&r.RouteNo, &r.HullRef, &r.GrossAmount, &r.ContainerCount, &r.Remarks, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullRouteByGrossAmount returns every emea hull route matching the gross amount.
func (s *Store) FindEmeaHullRouteByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaHullRoute, error) {
	const q = `SELECT route_no, hull_ref, gross_amount, container_count, remarks, country_code
		FROM qnm.emea_hull_route WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRouteByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRoute
	for rows.Next() {
		var r EmeaHullRoute
		if err := rows.Scan(&r.RouteNo, &r.HullRef, &r.GrossAmount, &r.ContainerCount, &r.Remarks, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

