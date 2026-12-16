// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandRouteByRouteNo returns every emea inland route matching the route no.
func (s *Store) FindEmeaInlandRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaInlandRoute, error) {
	const q = `SELECT route_no, inland_ref, priority, approved_flag, contact_email, effective_date
		FROM qnm.emea_inland_route WHERE route_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRoute
	for rows.Next() {
		var r EmeaInlandRoute
		if err := rows.Scan(&r.RouteNo, &r.InlandRef, &r.Priority, &r.ApprovedFlag, &r.ContactEmail, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandRouteByInsuredName returns every emea inland route matching the insured name.
func (s *Store) FindEmeaInlandRouteByInsuredName(ctx context.Context, insuredName string) ([]EmeaInlandRoute, error) {
	const q = `SELECT route_no, inland_ref, priority, approved_flag, contact_email, effective_date
		FROM qnm.emea_inland_route WHERE insured_name = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRouteByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRoute
	for rows.Next() {
		var r EmeaInlandRoute
		if err := rows.Scan(&r.RouteNo, &r.InlandRef, &r.Priority, &r.ApprovedFlag, &r.ContactEmail, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandRouteWithinTolerance2 validates emea inland route for the monthly bordereau.
func IsEmeaInlandRouteWithinTolerance2(amount float64, ceiling float64) bool {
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

