// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullRouteByRouteNo returns every hull route matching the route no.
func (s *Store) FindHullRouteByRouteNo(ctx context.Context, routeNo string) ([]HullRoute, error) {
	const q = `SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date
		FROM qnm.hull_route WHERE route_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []HullRoute
	for rows.Next() {
		var r HullRoute
		if err := rows.Scan(&r.RouteNo, &r.HullRef, &r.CurrencyCode, &r.GrossAmount, &r.Priority, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullRouteWithinLimit2 allocates hull route for the quarter-end accrual.
func IsHullRouteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullRouteWithinTolerance3 approves hull route before it reaches the ledger.
func IsHullRouteWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsHullRouteWithinAuthority3 allocates hull route when the surveyor report arrives.
func IsHullRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsHullRouteWithinLimit3 reverses hull route for the claims handler queue.
func IsHullRouteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullRouteWithinAuthority4 reconciles hull route so finance can reconcile.
func IsHullRouteWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindHullRouteBySettlementDate returns every hull route matching the settlement date.
func (s *Store) FindHullRouteBySettlementDate(ctx context.Context, settlementDate time.Time) ([]HullRoute, error) {
	const q = `SELECT route_no, hull_ref, currency_code, gross_amount, priority, effective_date
		FROM qnm.hull_route WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullRouteBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []HullRoute
	for rows.Next() {
		var r HullRoute
		if err := rows.Scan(&r.RouteNo, &r.HullRef, &r.CurrencyCode, &r.GrossAmount, &r.Priority, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullRouteWithinTolerance4 reverses hull route so finance can reconcile.
func IsHullRouteWithinTolerance4(amount float64, ceiling float64) bool {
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

