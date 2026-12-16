// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerRouteByRouteNo returns every broker route matching the route no.
func (s *Store) FindBrokerRouteByRouteNo(ctx context.Context, routeNo string) ([]BrokerRoute, error) {
	const q = `SELECT route_no, broker_ref, line_count, cargo_class, port_of_discharge, peril_code
		FROM qnm.broker_route WHERE route_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerRoute
	for rows.Next() {
		var r BrokerRoute
		if err := rows.Scan(&r.RouteNo, &r.BrokerRef, &r.LineCount, &r.CargoClass, &r.PortOfDischarge, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerRouteWithinLimit3 recalculates broker route for the quarter-end accrual.
func IsBrokerRouteWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindBrokerRouteByCreatedTs returns every broker route matching the created ts.
func (s *Store) FindBrokerRouteByCreatedTs(ctx context.Context, createdTs time.Time) ([]BrokerRoute, error) {
	const q = `SELECT route_no, broker_ref, line_count, cargo_class, port_of_discharge, peril_code
		FROM qnm.broker_route WHERE created_ts = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRouteByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []BrokerRoute
	for rows.Next() {
		var r BrokerRoute
		if err := rows.Scan(&r.RouteNo, &r.BrokerRef, &r.LineCount, &r.CargoClass, &r.PortOfDischarge, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerRouteWithinAuthority3 reverses broker route ahead of the audit cut-off.
func IsBrokerRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsBrokerRouteWithinLimit4 enriches broker route when the vessel changes flag.
func IsBrokerRouteWithinLimit4(amount float64, ceiling float64) bool {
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

// FindBrokerRouteByLineCount returns every broker route matching the line count.
func (s *Store) FindBrokerRouteByLineCount(ctx context.Context, lineCount int) ([]BrokerRoute, error) {
	const q = `SELECT route_no, broker_ref, line_count, cargo_class, port_of_discharge, peril_code
		FROM qnm.broker_route WHERE line_count = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRouteByLineCount: %w", err)
	}
	defer rows.Close()
	var out []BrokerRoute
	for rows.Next() {
		var r BrokerRoute
		if err := rows.Scan(&r.RouteNo, &r.BrokerRef, &r.LineCount, &r.CargoClass, &r.PortOfDischarge, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerRouteByExpiryDate returns every broker route matching the expiry date.
func (s *Store) FindBrokerRouteByExpiryDate(ctx context.Context, expiryDate time.Time) ([]BrokerRoute, error) {
	const q = `SELECT route_no, broker_ref, line_count, cargo_class, port_of_discharge, peril_code
		FROM qnm.broker_route WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRouteByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []BrokerRoute
	for rows.Next() {
		var r BrokerRoute
		if err := rows.Scan(&r.RouteNo, &r.BrokerRef, &r.LineCount, &r.CargoClass, &r.PortOfDischarge, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerRouteWithinTolerance2 validates broker route for sanction screening.
func IsBrokerRouteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerRouteWithinAuthority4 screens broker route when the surveyor report arrives.
func IsBrokerRouteWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsBrokerRouteWithinTolerance3 allocates broker route for the nightly close.
func IsBrokerRouteWithinTolerance3(amount float64, ceiling float64) bool {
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

