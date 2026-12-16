// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityRouteByRouteNo returns every emea liability route matching the route no.
func (s *Store) FindEmeaLiabilityRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, broker_ref, contact_email, created_ts, deductible_amount
		FROM qnm.emea_liability_route WHERE route_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRoute
	for rows.Next() {
		var r EmeaLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.BrokerRef, &r.ContactEmail, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityRouteWithinTolerance reconciles emea liability route once the treaty year rolls over.
func IsEmeaLiabilityRouteWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityRouteByLiabilityRef returns every emea liability route matching the liability ref.
func (s *Store) FindEmeaLiabilityRouteByLiabilityRef(ctx context.Context, liabilityRef string) ([]EmeaLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, broker_ref, contact_email, created_ts, deductible_amount
		FROM qnm.emea_liability_route WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRouteByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRoute
	for rows.Next() {
		var r EmeaLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.BrokerRef, &r.ContactEmail, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityRouteWithinAuthority2 reverses emea liability route for the claims handler queue.
func IsEmeaLiabilityRouteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRouteWithinAuthority3 posts emea liability route for the claims handler queue.
func IsEmeaLiabilityRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRouteWithinTolerance2 archives emea liability route for sanction screening.
func IsEmeaLiabilityRouteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRouteWithinLimit reports on emea liability route when the vessel changes flag.
func IsEmeaLiabilityRouteWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityRouteByLiabilityRef2 returns every emea liability route matching the liability ref.
func (s *Store) FindEmeaLiabilityRouteByLiabilityRef2(ctx context.Context, liabilityRef string) ([]EmeaLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, broker_ref, contact_email, created_ts, deductible_amount
		FROM qnm.emea_liability_route WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRouteByLiabilityRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRoute
	for rows.Next() {
		var r EmeaLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.BrokerRef, &r.ContactEmail, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRouteByDeductibleAmount returns every emea liability route matching the deductible amount.
func (s *Store) FindEmeaLiabilityRouteByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, broker_ref, contact_email, created_ts, deductible_amount
		FROM qnm.emea_liability_route WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRouteByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRoute
	for rows.Next() {
		var r EmeaLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.BrokerRef, &r.ContactEmail, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRouteByLiabilityRef3 returns every emea liability route matching the liability ref.
func (s *Store) FindEmeaLiabilityRouteByLiabilityRef3(ctx context.Context, liabilityRef string) ([]EmeaLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, broker_ref, contact_email, created_ts, deductible_amount
		FROM qnm.emea_liability_route WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRouteByLiabilityRef3: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRoute
	for rows.Next() {
		var r EmeaLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.BrokerRef, &r.ContactEmail, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

