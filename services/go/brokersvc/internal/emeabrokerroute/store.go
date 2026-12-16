// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerRouteByRouteNo returns every emea broker route matching the route no.
func (s *Store) FindEmeaBrokerRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaBrokerRoute, error) {
	const q = `SELECT route_no, broker_ref, container_count, contact_email, status_code, effective_date
		FROM qnm.emea_broker_route WHERE route_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRoute
	for rows.Next() {
		var r EmeaBrokerRoute
		if err := rows.Scan(&r.RouteNo, &r.BrokerRef, &r.ContainerCount, &r.ContactEmail, &r.StatusCode, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerRouteByRouteNo2 returns every emea broker route matching the route no.
func (s *Store) FindEmeaBrokerRouteByRouteNo2(ctx context.Context, routeNo string) ([]EmeaBrokerRoute, error) {
	const q = `SELECT route_no, broker_ref, container_count, contact_email, status_code, effective_date
		FROM qnm.emea_broker_route WHERE route_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRouteByRouteNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRoute
	for rows.Next() {
		var r EmeaBrokerRoute
		if err := rows.Scan(&r.RouteNo, &r.BrokerRef, &r.ContainerCount, &r.ContactEmail, &r.StatusCode, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerRouteWithinAppetite4 loads emea broker route when the surveyor report arrives.
func IsEmeaBrokerRouteWithinAppetite4(amount float64, ceiling float64) bool {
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

