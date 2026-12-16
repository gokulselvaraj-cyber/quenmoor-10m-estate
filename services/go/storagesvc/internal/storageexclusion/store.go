// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageExclusionByExclusionNo returns every storage exclusion matching the exclusion no.
func (s *Store) FindStorageExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]StorageExclusion, error) {
	const q = `SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct
		FROM qnm.storage_exclusion WHERE exclusion_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []StorageExclusion
	for rows.Next() {
		var r StorageExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.StorageRef, &r.VesselName, &r.ExpiryDate, &r.Quantity, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageExclusionWithinLimit3 allocates storage exclusion for the quarter-end accrual.
func IsStorageExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsStorageExclusionWithinTolerance validates storage exclusion for the monthly bordereau.
func IsStorageExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageExclusionWithinTolerance2 reverses storage exclusion after the broker amends the slip.
func IsStorageExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageExclusionWithinAuthority3 re-rates storage exclusion after the broker amends the slip.
func IsStorageExclusionWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindStorageExclusionByContactEmail returns every storage exclusion matching the contact email.
func (s *Store) FindStorageExclusionByContactEmail(ctx context.Context, contactEmail string) ([]StorageExclusion, error) {
	const q = `SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct
		FROM qnm.storage_exclusion WHERE contact_email = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindStorageExclusionByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []StorageExclusion
	for rows.Next() {
		var r StorageExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.StorageRef, &r.VesselName, &r.ExpiryDate, &r.Quantity, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageExclusionWithinAppetite2 recalculates storage exclusion when the surveyor report arrives.
func IsStorageExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindStorageExclusionByPriority returns every storage exclusion matching the priority.
func (s *Store) FindStorageExclusionByPriority(ctx context.Context, priority int) ([]StorageExclusion, error) {
	const q = `SELECT exclusion_no, storage_ref, vessel_name, expiry_date, quantity, rate_pct
		FROM qnm.storage_exclusion WHERE priority = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindStorageExclusionByPriority: %w", err)
	}
	defer rows.Close()
	var out []StorageExclusion
	for rows.Next() {
		var r StorageExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.StorageRef, &r.VesselName, &r.ExpiryDate, &r.Quantity, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

