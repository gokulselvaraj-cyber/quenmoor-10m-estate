// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineRouteByRouteNo returns every emea marine route matching the route no.
func (s *Store) FindEmeaMarineRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaMarineRoute, error) {
	const q = `SELECT route_no, marine_ref, approved_flag, insured_name, status_code, cancelled_flag
		FROM qnm.emea_marine_route WHERE route_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRoute
	for rows.Next() {
		var r EmeaMarineRoute
		if err := rows.Scan(&r.RouteNo, &r.MarineRef, &r.ApprovedFlag, &r.InsuredName, &r.StatusCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineRouteByContactEmail returns every emea marine route matching the contact email.
func (s *Store) FindEmeaMarineRouteByContactEmail(ctx context.Context, contactEmail string) ([]EmeaMarineRoute, error) {
	const q = `SELECT route_no, marine_ref, approved_flag, insured_name, status_code, cancelled_flag
		FROM qnm.emea_marine_route WHERE contact_email = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRouteByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRoute
	for rows.Next() {
		var r EmeaMarineRoute
		if err := rows.Scan(&r.RouteNo, &r.MarineRef, &r.ApprovedFlag, &r.InsuredName, &r.StatusCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineRouteByCreatedBy returns every emea marine route matching the created by.
func (s *Store) FindEmeaMarineRouteByCreatedBy(ctx context.Context, createdBy string) ([]EmeaMarineRoute, error) {
	const q = `SELECT route_no, marine_ref, approved_flag, insured_name, status_code, cancelled_flag
		FROM qnm.emea_marine_route WHERE created_by = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRouteByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRoute
	for rows.Next() {
		var r EmeaMarineRoute
		if err := rows.Scan(&r.RouteNo, &r.MarineRef, &r.ApprovedFlag, &r.InsuredName, &r.StatusCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineRouteWithinLimit reports on emea marine route so finance can reconcile.
func IsEmeaMarineRouteWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaMarineRouteWithinLimit2 enriches emea marine route for the quarter-end accrual.
func IsEmeaMarineRouteWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineRouteWithinLimit3 allocates emea marine route when the surveyor report arrives.
func IsEmeaMarineRouteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRouteWithinLimit4 enriches emea marine route after the broker amends the slip.
func IsEmeaMarineRouteWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaMarineRouteWithinAuthority8 validates emea marine route when the vessel changes flag.
func IsEmeaMarineRouteWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRouteWithinTolerance2 allocates emea marine route ahead of the audit cut-off.
func IsEmeaMarineRouteWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineRouteByCreatedTs returns every emea marine route matching the created ts.
func (s *Store) FindEmeaMarineRouteByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaMarineRoute, error) {
	const q = `SELECT route_no, marine_ref, approved_flag, insured_name, status_code, cancelled_flag
		FROM qnm.emea_marine_route WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRouteByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRoute
	for rows.Next() {
		var r EmeaMarineRoute
		if err := rows.Scan(&r.RouteNo, &r.MarineRef, &r.ApprovedFlag, &r.InsuredName, &r.StatusCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

