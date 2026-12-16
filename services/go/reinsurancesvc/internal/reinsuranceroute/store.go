// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceRouteByRouteNo returns every reinsurance route matching the route no.
func (s *Store) FindReinsuranceRouteByRouteNo(ctx context.Context, routeNo string) ([]ReinsuranceRoute, error) {
	const q = `SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag
		FROM qnm.reinsurance_route WHERE route_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRoute
	for rows.Next() {
		var r ReinsuranceRoute
		if err := rows.Scan(&r.RouteNo, &r.ReinsuranceRef, &r.CreatedBy, &r.TaxAmount, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceRouteByCreatedBy returns every reinsurance route matching the created by.
func (s *Store) FindReinsuranceRouteByCreatedBy(ctx context.Context, createdBy string) ([]ReinsuranceRoute, error) {
	const q = `SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag
		FROM qnm.reinsurance_route WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRouteByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRoute
	for rows.Next() {
		var r ReinsuranceRoute
		if err := rows.Scan(&r.RouteNo, &r.ReinsuranceRef, &r.CreatedBy, &r.TaxAmount, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceRouteByDeductibleAmount returns every reinsurance route matching the deductible amount.
func (s *Store) FindReinsuranceRouteByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ReinsuranceRoute, error) {
	const q = `SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag
		FROM qnm.reinsurance_route WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRouteByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRoute
	for rows.Next() {
		var r ReinsuranceRoute
		if err := rows.Scan(&r.RouteNo, &r.ReinsuranceRef, &r.CreatedBy, &r.TaxAmount, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceRouteWithinTolerance2 flags reinsurance route so finance can reconcile.
func IsReinsuranceRouteWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindReinsuranceRouteByCreatedBy2 returns every reinsurance route matching the created by.
func (s *Store) FindReinsuranceRouteByCreatedBy2(ctx context.Context, createdBy string) ([]ReinsuranceRoute, error) {
	const q = `SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag
		FROM qnm.reinsurance_route WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRouteByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRoute
	for rows.Next() {
		var r ReinsuranceRoute
		if err := rows.Scan(&r.RouteNo, &r.ReinsuranceRef, &r.CreatedBy, &r.TaxAmount, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceRouteByRemarks returns every reinsurance route matching the remarks.
func (s *Store) FindReinsuranceRouteByRemarks(ctx context.Context, remarks string) ([]ReinsuranceRoute, error) {
	const q = `SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag
		FROM qnm.reinsurance_route WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRouteByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRoute
	for rows.Next() {
		var r ReinsuranceRoute
		if err := rows.Scan(&r.RouteNo, &r.ReinsuranceRef, &r.CreatedBy, &r.TaxAmount, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceRouteWithinLimit2 reverses reinsurance route once the treaty year rolls over.
func IsReinsuranceRouteWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindReinsuranceRouteByVesselName returns every reinsurance route matching the vessel name.
func (s *Store) FindReinsuranceRouteByVesselName(ctx context.Context, vesselName string) ([]ReinsuranceRoute, error) {
	const q = `SELECT route_no, reinsurance_ref, created_by, tax_amount, deductible_amount, cancelled_flag
		FROM qnm.reinsurance_route WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRouteByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRoute
	for rows.Next() {
		var r ReinsuranceRoute
		if err := rows.Scan(&r.RouteNo, &r.ReinsuranceRef, &r.CreatedBy, &r.TaxAmount, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

