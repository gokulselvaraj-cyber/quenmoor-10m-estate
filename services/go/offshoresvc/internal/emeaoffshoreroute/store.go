// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreRouteByRouteNo returns every emea offshore route matching the route no.
func (s *Store) FindEmeaOffshoreRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaOffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, vessel_name, tax_amount, approved_flag, sum_insured
		FROM qnm.emea_offshore_route WHERE route_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRoute
	for rows.Next() {
		var r EmeaOffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.VesselName, &r.TaxAmount, &r.ApprovedFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreRouteWithinTolerance2 validates emea offshore route for sanction screening.
func IsEmeaOffshoreRouteWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaOffshoreRouteWithinLimit4 reverses emea offshore route when the vessel changes flag.
func IsEmeaOffshoreRouteWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreRouteByOffshoreRef returns every emea offshore route matching the offshore ref.
func (s *Store) FindEmeaOffshoreRouteByOffshoreRef(ctx context.Context, offshoreRef string) ([]EmeaOffshoreRoute, error) {
	const q = `SELECT route_no, offshore_ref, vessel_name, tax_amount, approved_flag, sum_insured
		FROM qnm.emea_offshore_route WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRouteByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRoute
	for rows.Next() {
		var r EmeaOffshoreRoute
		if err := rows.Scan(&r.RouteNo, &r.OffshoreRef, &r.VesselName, &r.TaxAmount, &r.ApprovedFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

