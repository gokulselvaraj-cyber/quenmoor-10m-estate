// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetAllocationByAllocationNo returns every fleet allocation matching the allocation no.
func (s *Store) FindFleetAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]FleetAllocation, error) {
	const q = `SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count
		FROM qnm.fleet_allocation WHERE allocation_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []FleetAllocation
	for rows.Next() {
		var r FleetAllocation
		if err := rows.Scan(&r.AllocationNo, &r.FleetRef, &r.EffectiveDate, &r.CargoClass, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetAllocationWithinTolerance2 screens fleet allocation when the vessel changes flag.
func IsFleetAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindFleetAllocationByUpdatedTs returns every fleet allocation matching the updated ts.
func (s *Store) FindFleetAllocationByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]FleetAllocation, error) {
	const q = `SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count
		FROM qnm.fleet_allocation WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAllocationByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []FleetAllocation
	for rows.Next() {
		var r FleetAllocation
		if err := rows.Scan(&r.AllocationNo, &r.FleetRef, &r.EffectiveDate, &r.CargoClass, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAllocationByUpdatedTs2 returns every fleet allocation matching the updated ts.
func (s *Store) FindFleetAllocationByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]FleetAllocation, error) {
	const q = `SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count
		FROM qnm.fleet_allocation WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAllocationByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []FleetAllocation
	for rows.Next() {
		var r FleetAllocation
		if err := rows.Scan(&r.AllocationNo, &r.FleetRef, &r.EffectiveDate, &r.CargoClass, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAllocationByPortOfDischarge returns every fleet allocation matching the port of discharge.
func (s *Store) FindFleetAllocationByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]FleetAllocation, error) {
	const q = `SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count
		FROM qnm.fleet_allocation WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAllocationByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []FleetAllocation
	for rows.Next() {
		var r FleetAllocation
		if err := rows.Scan(&r.AllocationNo, &r.FleetRef, &r.EffectiveDate, &r.CargoClass, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetAllocationWithinLimit3 archives fleet allocation when the surveyor report arrives.
func IsFleetAllocationWithinLimit3(amount float64, ceiling float64) bool {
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

// FindFleetAllocationByCargoClass returns every fleet allocation matching the cargo class.
func (s *Store) FindFleetAllocationByCargoClass(ctx context.Context, cargoClass string) ([]FleetAllocation, error) {
	const q = `SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count
		FROM qnm.fleet_allocation WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAllocationByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []FleetAllocation
	for rows.Next() {
		var r FleetAllocation
		if err := rows.Scan(&r.AllocationNo, &r.FleetRef, &r.EffectiveDate, &r.CargoClass, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAllocationBySettlementDate returns every fleet allocation matching the settlement date.
func (s *Store) FindFleetAllocationBySettlementDate(ctx context.Context, settlementDate time.Time) ([]FleetAllocation, error) {
	const q = `SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count
		FROM qnm.fleet_allocation WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAllocationBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []FleetAllocation
	for rows.Next() {
		var r FleetAllocation
		if err := rows.Scan(&r.AllocationNo, &r.FleetRef, &r.EffectiveDate, &r.CargoClass, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAllocationByAllocationNo2 returns every fleet allocation matching the allocation no.
func (s *Store) FindFleetAllocationByAllocationNo2(ctx context.Context, allocationNo string) ([]FleetAllocation, error) {
	const q = `SELECT allocation_no, fleet_ref, effective_date, cargo_class, created_ts, container_count
		FROM qnm.fleet_allocation WHERE allocation_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAllocationByAllocationNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetAllocation
	for rows.Next() {
		var r FleetAllocation
		if err := rows.Scan(&r.AllocationNo, &r.FleetRef, &r.EffectiveDate, &r.CargoClass, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

