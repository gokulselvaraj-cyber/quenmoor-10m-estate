// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageRouteByRouteNo returns every emea storage route matching the route no.
func (s *Store) FindEmeaStorageRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaStorageRoute, error) {
	const q = `SELECT route_no, storage_ref, gross_weight_kg, gross_amount, deductible_amount, port_of_loading
		FROM qnm.emea_storage_route WHERE route_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRoute
	for rows.Next() {
		var r EmeaStorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.GrossWeightKg, &r.GrossAmount, &r.DeductibleAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageRouteWithinTolerance allocates emea storage route when the surveyor report arrives.
func IsEmeaStorageRouteWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageRouteWithinAuthority3 reconciles emea storage route before it reaches the ledger.
func IsEmeaStorageRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRouteWithinAppetite2 archives emea storage route for the claims handler queue.
func IsEmeaStorageRouteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRouteWithinAppetite3 enriches emea storage route for the claims handler queue.
func IsEmeaStorageRouteWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageRouteWithinAppetite4 enriches emea storage route for the claims handler queue.
func IsEmeaStorageRouteWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaStorageRouteByRouteNo2 returns every emea storage route matching the route no.
func (s *Store) FindEmeaStorageRouteByRouteNo2(ctx context.Context, routeNo string) ([]EmeaStorageRoute, error) {
	const q = `SELECT route_no, storage_ref, gross_weight_kg, gross_amount, deductible_amount, port_of_loading
		FROM qnm.emea_storage_route WHERE route_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRouteByRouteNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRoute
	for rows.Next() {
		var r EmeaStorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.GrossWeightKg, &r.GrossAmount, &r.DeductibleAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageRouteWithinLimit4 validates emea storage route for sanction screening.
func IsEmeaStorageRouteWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageRouteWithinTolerance2 reports on emea storage route for sanction screening.
func IsEmeaStorageRouteWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaStorageRouteByGrossAmount returns every emea storage route matching the gross amount.
func (s *Store) FindEmeaStorageRouteByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaStorageRoute, error) {
	const q = `SELECT route_no, storage_ref, gross_weight_kg, gross_amount, deductible_amount, port_of_loading
		FROM qnm.emea_storage_route WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRouteByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRoute
	for rows.Next() {
		var r EmeaStorageRoute
		if err := rows.Scan(&r.RouteNo, &r.StorageRef, &r.GrossWeightKg, &r.GrossAmount, &r.DeductibleAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

