// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads storage route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageRouteByRouteNo returns every storage route matching the route no.
func (s *Store) FindStorageRouteByRouteNo(ctx context.Context, routeNo string) ([]StorageRoute, error) {
	const q = `SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref
		FROM qnm.storage_route WHERE route_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []StorageRoute
	for rows.Next() {
		var r StorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.GrossAmount, &r.PortOfDischarge, &r.ReserveAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageRouteWithinAuthority6 reports on storage route after the broker amends the slip.
func IsStorageRouteWithinAuthority6(amount float64, ceiling float64) bool {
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

// FindStorageRouteByRouteNo2 returns every storage route matching the route no.
func (s *Store) FindStorageRouteByRouteNo2(ctx context.Context, routeNo string) ([]StorageRoute, error) {
	const q = `SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref
		FROM qnm.storage_route WHERE route_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRouteByRouteNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageRoute
	for rows.Next() {
		var r StorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.GrossAmount, &r.PortOfDischarge, &r.ReserveAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageRouteByGrossWeightKg returns every storage route matching the gross weight kg.
func (s *Store) FindStorageRouteByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]StorageRoute, error) {
	const q = `SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref
		FROM qnm.storage_route WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRouteByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []StorageRoute
	for rows.Next() {
		var r StorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.GrossAmount, &r.PortOfDischarge, &r.ReserveAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageRouteByUpdatedTs returns every storage route matching the updated ts.
func (s *Store) FindStorageRouteByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]StorageRoute, error) {
	const q = `SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref
		FROM qnm.storage_route WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRouteByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []StorageRoute
	for rows.Next() {
		var r StorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.GrossAmount, &r.PortOfDischarge, &r.ReserveAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageRouteByRouteNo3 returns every storage route matching the route no.
func (s *Store) FindStorageRouteByRouteNo3(ctx context.Context, routeNo string) ([]StorageRoute, error) {
	const q = `SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref
		FROM qnm.storage_route WHERE route_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRouteByRouteNo3: %w", err)
	}
	defer rows.Close()
	var out []StorageRoute
	for rows.Next() {
		var r StorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.GrossAmount, &r.PortOfDischarge, &r.ReserveAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

