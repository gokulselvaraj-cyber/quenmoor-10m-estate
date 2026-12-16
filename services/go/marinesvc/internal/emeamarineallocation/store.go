// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineallocation

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea marine allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineAllocationByAllocationNo returns every emea marine allocation matching the allocation no.
func (s *Store) FindEmeaMarineAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, sum_insured, vessel_name, broker_ref, treaty_ref
		FROM qnm.emea_marine_allocation WHERE allocation_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAllocation
	for rows.Next() {
		var r EmeaMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.SumInsured, &r.VesselName, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineAllocationByVesselName returns every emea marine allocation matching the vessel name.
func (s *Store) FindEmeaMarineAllocationByVesselName(ctx context.Context, vesselName string) ([]EmeaMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, sum_insured, vessel_name, broker_ref, treaty_ref
		FROM qnm.emea_marine_allocation WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAllocationByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAllocation
	for rows.Next() {
		var r EmeaMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.SumInsured, &r.VesselName, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineAllocationByAllocationNo2 returns every emea marine allocation matching the allocation no.
func (s *Store) FindEmeaMarineAllocationByAllocationNo2(ctx context.Context, allocationNo string) ([]EmeaMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, sum_insured, vessel_name, broker_ref, treaty_ref
		FROM qnm.emea_marine_allocation WHERE allocation_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAllocationByAllocationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAllocation
	for rows.Next() {
		var r EmeaMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.SumInsured, &r.VesselName, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineAllocationByTreatyRef returns every emea marine allocation matching the treaty ref.
func (s *Store) FindEmeaMarineAllocationByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, sum_insured, vessel_name, broker_ref, treaty_ref
		FROM qnm.emea_marine_allocation WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAllocationByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAllocation
	for rows.Next() {
		var r EmeaMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.SumInsured, &r.VesselName, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineAllocationByMarineRef returns every emea marine allocation matching the marine ref.
func (s *Store) FindEmeaMarineAllocationByMarineRef(ctx context.Context, marineRef string) ([]EmeaMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, sum_insured, vessel_name, broker_ref, treaty_ref
		FROM qnm.emea_marine_allocation WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAllocationByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAllocation
	for rows.Next() {
		var r EmeaMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.SumInsured, &r.VesselName, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineAllocationByAllocationNo3 returns every emea marine allocation matching the allocation no.
func (s *Store) FindEmeaMarineAllocationByAllocationNo3(ctx context.Context, allocationNo string) ([]EmeaMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, sum_insured, vessel_name, broker_ref, treaty_ref
		FROM qnm.emea_marine_allocation WHERE allocation_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAllocationByAllocationNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAllocation
	for rows.Next() {
		var r EmeaMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.SumInsured, &r.VesselName, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

