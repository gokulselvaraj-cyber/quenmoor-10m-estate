// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstorageroute

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads apac storage route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageRouteByRouteNo returns every apac storage route matching the route no.
func (s *Store) FindApacStorageRouteByRouteNo(ctx context.Context, routeNo string) ([]ApacStorageRoute, error) {
	const q = `SELECT route_no, storage_ref, cancelled_flag, container_count, vessel_name, created_by
		FROM qnm.apac_storage_route WHERE route_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRoute
	for rows.Next() {
		var r ApacStorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.CancelledFlag, &r.ContainerCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageRouteByContainerCount returns every apac storage route matching the container count.
func (s *Store) FindApacStorageRouteByContainerCount(ctx context.Context, containerCount int) ([]ApacStorageRoute, error) {
	const q = `SELECT route_no, storage_ref, cancelled_flag, container_count, vessel_name, created_by
		FROM qnm.apac_storage_route WHERE container_count = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRouteByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRoute
	for rows.Next() {
		var r ApacStorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.CancelledFlag, &r.ContainerCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageRouteByCreatedBy returns every apac storage route matching the created by.
func (s *Store) FindApacStorageRouteByCreatedBy(ctx context.Context, createdBy string) ([]ApacStorageRoute, error) {
	const q = `SELECT route_no, storage_ref, cancelled_flag, container_count, vessel_name, created_by
		FROM qnm.apac_storage_route WHERE created_by = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRouteByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRoute
	for rows.Next() {
		var r ApacStorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.CancelledFlag, &r.ContainerCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageRouteBySettlementDate returns every apac storage route matching the settlement date.
func (s *Store) FindApacStorageRouteBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ApacStorageRoute, error) {
	const q = `SELECT route_no, storage_ref, cancelled_flag, container_count, vessel_name, created_by
		FROM qnm.apac_storage_route WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRouteBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRoute
	for rows.Next() {
		var r ApacStorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.CancelledFlag, &r.ContainerCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageRouteByVesselName returns every apac storage route matching the vessel name.
func (s *Store) FindApacStorageRouteByVesselName(ctx context.Context, vesselName string) ([]ApacStorageRoute, error) {
	const q = `SELECT route_no, storage_ref, cancelled_flag, container_count, vessel_name, created_by
		FROM qnm.apac_storage_route WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRouteByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRoute
	for rows.Next() {
		var r ApacStorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.CancelledFlag, &r.ContainerCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageRouteByCountryCode returns every apac storage route matching the country code.
func (s *Store) FindApacStorageRouteByCountryCode(ctx context.Context, countryCode string) ([]ApacStorageRoute, error) {
	const q = `SELECT route_no, storage_ref, cancelled_flag, container_count, vessel_name, created_by
		FROM qnm.apac_storage_route WHERE country_code = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRouteByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRoute
	for rows.Next() {
		var r ApacStorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.CancelledFlag, &r.ContainerCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

