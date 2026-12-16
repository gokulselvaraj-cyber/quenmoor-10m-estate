// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectroute

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea project route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectRouteByRouteNo returns every emea project route matching the route no.
func (s *Store) FindEmeaProjectRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaProjectRoute, error) {
	const q = `SELECT route_no, project_ref, deductible_amount, cargo_class, effective_date, contact_email
		FROM qnm.emea_project_route WHERE route_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRoute
	for rows.Next() {
		var r EmeaProjectRoute
		if err := rows.Scan(&r.RouteNo, &r.ProjectRef, &r.DeductibleAmount, &r.CargoClass, &r.EffectiveDate, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectRouteByDeductibleAmount returns every emea project route matching the deductible amount.
func (s *Store) FindEmeaProjectRouteByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaProjectRoute, error) {
	const q = `SELECT route_no, project_ref, deductible_amount, cargo_class, effective_date, contact_email
		FROM qnm.emea_project_route WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRouteByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRoute
	for rows.Next() {
		var r EmeaProjectRoute
		if err := rows.Scan(&r.RouteNo, &r.ProjectRef, &r.DeductibleAmount, &r.CargoClass, &r.EffectiveDate, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

