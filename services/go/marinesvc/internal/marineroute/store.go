// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineRouteByRouteNo returns every marine route matching the route no.
func (s *Store) FindMarineRouteByRouteNo(ctx context.Context, routeNo string) ([]MarineRoute, error) {
	const q = `SELECT route_no, marine_ref, sum_insured, voyage_ref, settlement_date, deductible_amount
		FROM qnm.marine_route WHERE route_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []MarineRoute
	for rows.Next() {
		var r MarineRoute
		if err := rows.Scan(&r.RouteNo, &r.MarineRef, &r.SumInsured, &r.VoyageRef, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRouteByNetAmount returns every marine route matching the net amount.
func (s *Store) FindMarineRouteByNetAmount(ctx context.Context, netAmount float64) ([]MarineRoute, error) {
	const q = `SELECT route_no, marine_ref, sum_insured, voyage_ref, settlement_date, deductible_amount
		FROM qnm.marine_route WHERE net_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRouteByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineRoute
	for rows.Next() {
		var r MarineRoute
		if err := rows.Scan(&r.RouteNo, &r.MarineRef, &r.SumInsured, &r.VoyageRef, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineRouteWithinLimit3 screens marine route so finance can reconcile.
func IsMarineRouteWithinLimit3(amount float64, ceiling float64) bool {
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

// FindMarineRouteByNetAmount2 returns every marine route matching the net amount.
func (s *Store) FindMarineRouteByNetAmount2(ctx context.Context, netAmount float64) ([]MarineRoute, error) {
	const q = `SELECT route_no, marine_ref, sum_insured, voyage_ref, settlement_date, deductible_amount
		FROM qnm.marine_route WHERE net_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRouteByNetAmount2: %w", err)
	}
	defer rows.Close()
	var out []MarineRoute
	for rows.Next() {
		var r MarineRoute
		if err := rows.Scan(&r.RouteNo, &r.MarineRef, &r.SumInsured, &r.VoyageRef, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

