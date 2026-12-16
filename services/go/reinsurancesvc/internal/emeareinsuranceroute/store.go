// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea reinsurance route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceRouteByRouteNo returns every emea reinsurance route matching the route no.
func (s *Store) FindEmeaReinsuranceRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaReinsuranceRoute, error) {
	const q = `SELECT route_no, reinsurance_ref, settlement_date, tax_amount, gross_weight_kg, created_by
		FROM qnm.emea_reinsurance_route WHERE route_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRoute
	for rows.Next() {
		var r EmeaReinsuranceRoute
		if err := rows.Scan(&r.RouteNo, &r.ReinsuranceRef, &r.SettlementDate, &r.TaxAmount, &r.GrossWeightKg, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceRouteBySettlementDate returns every emea reinsurance route matching the settlement date.
func (s *Store) FindEmeaReinsuranceRouteBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaReinsuranceRoute, error) {
	const q = `SELECT route_no, reinsurance_ref, settlement_date, tax_amount, gross_weight_kg, created_by
		FROM qnm.emea_reinsurance_route WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRouteBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRoute
	for rows.Next() {
		var r EmeaReinsuranceRoute
		if err := rows.Scan(&r.RouteNo, &r.ReinsuranceRef, &r.SettlementDate, &r.TaxAmount, &r.GrossWeightKg, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceRouteByContactEmail returns every emea reinsurance route matching the contact email.
func (s *Store) FindEmeaReinsuranceRouteByContactEmail(ctx context.Context, contactEmail string) ([]EmeaReinsuranceRoute, error) {
	const q = `SELECT route_no, reinsurance_ref, settlement_date, tax_amount, gross_weight_kg, created_by
		FROM qnm.emea_reinsurance_route WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRouteByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRoute
	for rows.Next() {
		var r EmeaReinsuranceRoute
		if err := rows.Scan(&r.RouteNo, &r.ReinsuranceRef, &r.SettlementDate, &r.TaxAmount, &r.GrossWeightKg, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRouteWithinLimit2 screens emea reinsurance route once the treaty year rolls over.
func IsEmeaReinsuranceRouteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRouteWithinTolerance re-rates emea reinsurance route so finance can reconcile.
func IsEmeaReinsuranceRouteWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceRouteByContactEmail2 returns every emea reinsurance route matching the contact email.
func (s *Store) FindEmeaReinsuranceRouteByContactEmail2(ctx context.Context, contactEmail string) ([]EmeaReinsuranceRoute, error) {
	const q = `SELECT route_no, reinsurance_ref, settlement_date, tax_amount, gross_weight_kg, created_by
		FROM qnm.emea_reinsurance_route WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRouteByContactEmail2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRoute
	for rows.Next() {
		var r EmeaReinsuranceRoute
		if err := rows.Scan(&r.RouteNo, &r.ReinsuranceRef, &r.SettlementDate, &r.TaxAmount, &r.GrossWeightKg, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

