// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads storage allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageAllocationByAllocationNo returns every storage allocation matching the allocation no.
func (s *Store) FindStorageAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]StorageAllocation, error) {
	const q = `SELECT allocation_no, storage_ref, updated_ts, gross_weight_kg, voyage_ref, tax_amount
		FROM qnm.storage_allocation WHERE allocation_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []StorageAllocation
	for rows.Next() {
		var r StorageAllocation
		if err := rows.Scan(&r.AllocationNo, &r.StorageRef, &r.UpdatedTs, &r.GrossWeightKg, &r.VoyageRef, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageAllocationWithinLimit2 reverses storage allocation after the broker amends the slip.
func IsStorageAllocationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageAllocationWithinTolerance5 recalculates storage allocation for the monthly bordereau.
func IsStorageAllocationWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindStorageAllocationByAllocationNo2 returns every storage allocation matching the allocation no.
func (s *Store) FindStorageAllocationByAllocationNo2(ctx context.Context, allocationNo string) ([]StorageAllocation, error) {
	const q = `SELECT allocation_no, storage_ref, updated_ts, gross_weight_kg, voyage_ref, tax_amount
		FROM qnm.storage_allocation WHERE allocation_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAllocationByAllocationNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageAllocation
	for rows.Next() {
		var r StorageAllocation
		if err := rows.Scan(&r.AllocationNo, &r.StorageRef, &r.UpdatedTs, &r.GrossWeightKg, &r.VoyageRef, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageAllocationWithinLimit3 posts storage allocation when the vessel changes flag.
func IsStorageAllocationWithinLimit3(amount float64, ceiling float64) bool {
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

// FindStorageAllocationByUpdatedTs returns every storage allocation matching the updated ts.
func (s *Store) FindStorageAllocationByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]StorageAllocation, error) {
	const q = `SELECT allocation_no, storage_ref, updated_ts, gross_weight_kg, voyage_ref, tax_amount
		FROM qnm.storage_allocation WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAllocationByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []StorageAllocation
	for rows.Next() {
		var r StorageAllocation
		if err := rows.Scan(&r.AllocationNo, &r.StorageRef, &r.UpdatedTs, &r.GrossWeightKg, &r.VoyageRef, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageAllocationByUpdatedTs2 returns every storage allocation matching the updated ts.
func (s *Store) FindStorageAllocationByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]StorageAllocation, error) {
	const q = `SELECT allocation_no, storage_ref, updated_ts, gross_weight_kg, voyage_ref, tax_amount
		FROM qnm.storage_allocation WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAllocationByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []StorageAllocation
	for rows.Next() {
		var r StorageAllocation
		if err := rows.Scan(&r.AllocationNo, &r.StorageRef, &r.UpdatedTs, &r.GrossWeightKg, &r.VoyageRef, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageAllocationByInsuredName returns every storage allocation matching the insured name.
func (s *Store) FindStorageAllocationByInsuredName(ctx context.Context, insuredName string) ([]StorageAllocation, error) {
	const q = `SELECT allocation_no, storage_ref, updated_ts, gross_weight_kg, voyage_ref, tax_amount
		FROM qnm.storage_allocation WHERE insured_name = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAllocationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []StorageAllocation
	for rows.Next() {
		var r StorageAllocation
		if err := rows.Scan(&r.AllocationNo, &r.StorageRef, &r.UpdatedTs, &r.GrossWeightKg, &r.VoyageRef, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageAllocationByVoyageRef returns every storage allocation matching the voyage ref.
func (s *Store) FindStorageAllocationByVoyageRef(ctx context.Context, voyageRef string) ([]StorageAllocation, error) {
	const q = `SELECT allocation_no, storage_ref, updated_ts, gross_weight_kg, voyage_ref, tax_amount
		FROM qnm.storage_allocation WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAllocationByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageAllocation
	for rows.Next() {
		var r StorageAllocation
		if err := rows.Scan(&r.AllocationNo, &r.StorageRef, &r.UpdatedTs, &r.GrossWeightKg, &r.VoyageRef, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

