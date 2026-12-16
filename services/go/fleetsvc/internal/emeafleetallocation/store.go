// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetAllocationByAllocationNo returns every emea fleet allocation matching the allocation no.
func (s *Store) FindEmeaFleetAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaFleetAllocation, error) {
	const q = `SELECT allocation_no, fleet_ref, created_by, cargo_class, voyage_ref, updated_ts
		FROM qnm.emea_fleet_allocation WHERE allocation_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAllocation
	for rows.Next() {
		var r EmeaFleetAllocation
		if err := rows.Scan(&r.AllocationNo, &r.FleetRef, &r.CreatedBy, &r.CargoClass, &r.VoyageRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetAllocationByCreatedTs returns every emea fleet allocation matching the created ts.
func (s *Store) FindEmeaFleetAllocationByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaFleetAllocation, error) {
	const q = `SELECT allocation_no, fleet_ref, created_by, cargo_class, voyage_ref, updated_ts
		FROM qnm.emea_fleet_allocation WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAllocationByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAllocation
	for rows.Next() {
		var r EmeaFleetAllocation
		if err := rows.Scan(&r.AllocationNo, &r.FleetRef, &r.CreatedBy, &r.CargoClass, &r.VoyageRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetAllocationByBrokerRef returns every emea fleet allocation matching the broker ref.
func (s *Store) FindEmeaFleetAllocationByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaFleetAllocation, error) {
	const q = `SELECT allocation_no, fleet_ref, created_by, cargo_class, voyage_ref, updated_ts
		FROM qnm.emea_fleet_allocation WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAllocationByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAllocation
	for rows.Next() {
		var r EmeaFleetAllocation
		if err := rows.Scan(&r.AllocationNo, &r.FleetRef, &r.CreatedBy, &r.CargoClass, &r.VoyageRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetAllocationWithinLimit2 allocates emea fleet allocation so finance can reconcile.
func IsEmeaFleetAllocationWithinLimit2(amount float64, ceiling float64) bool {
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

