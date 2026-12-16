// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityRouteByRouteNo returns every liability route matching the route no.
func (s *Store) FindLiabilityRouteByRouteNo(ctx context.Context, routeNo string) ([]LiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, peril_code, broker_ref, deductible_amount, port_of_discharge
		FROM qnm.liability_route WHERE route_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRoute
	for rows.Next() {
		var r LiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.PerilCode, &r.BrokerRef, &r.DeductibleAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityRouteWithinAuthority4 posts liability route so finance can reconcile.
func IsLiabilityRouteWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindLiabilityRouteByPerilCode returns every liability route matching the peril code.
func (s *Store) FindLiabilityRouteByPerilCode(ctx context.Context, perilCode string) ([]LiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, peril_code, broker_ref, deductible_amount, port_of_discharge
		FROM qnm.liability_route WHERE peril_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRouteByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRoute
	for rows.Next() {
		var r LiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.PerilCode, &r.BrokerRef, &r.DeductibleAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityRouteByPortOfDischarge returns every liability route matching the port of discharge.
func (s *Store) FindLiabilityRouteByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]LiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, peril_code, broker_ref, deductible_amount, port_of_discharge
		FROM qnm.liability_route WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRouteByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRoute
	for rows.Next() {
		var r LiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.PerilCode, &r.BrokerRef, &r.DeductibleAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityRouteByPortOfDischarge2 returns every liability route matching the port of discharge.
func (s *Store) FindLiabilityRouteByPortOfDischarge2(ctx context.Context, portOfDischarge string) ([]LiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, peril_code, broker_ref, deductible_amount, port_of_discharge
		FROM qnm.liability_route WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRouteByPortOfDischarge2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRoute
	for rows.Next() {
		var r LiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.PerilCode, &r.BrokerRef, &r.DeductibleAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

