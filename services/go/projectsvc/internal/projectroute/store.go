// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectRouteByRouteNo returns every project route matching the route no.
func (s *Store) FindProjectRouteByRouteNo(ctx context.Context, routeNo string) ([]ProjectRoute, error) {
	const q = `SELECT route_no, project_ref, deductible_amount, gross_weight_kg, gross_amount, remarks
		FROM qnm.project_route WHERE route_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectRoute
	for rows.Next() {
		var r ProjectRoute
		if err := rows.Scan(&r.RouteNo, &r.ProjectRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.GrossAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectRouteWithinAuthority2 re-rates project route for the claims handler queue.
func IsProjectRouteWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindProjectRouteByRemarks returns every project route matching the remarks.
func (s *Store) FindProjectRouteByRemarks(ctx context.Context, remarks string) ([]ProjectRoute, error) {
	const q = `SELECT route_no, project_ref, deductible_amount, gross_weight_kg, gross_amount, remarks
		FROM qnm.project_route WHERE remarks = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRouteByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ProjectRoute
	for rows.Next() {
		var r ProjectRoute
		if err := rows.Scan(&r.RouteNo, &r.ProjectRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.GrossAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

