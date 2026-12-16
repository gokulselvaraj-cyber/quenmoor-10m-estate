// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageAllocationByAllocationNo returns every emea storage allocation matching the allocation no.
func (s *Store) FindEmeaStorageAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaStorageAllocation, error) {
	const q = `SELECT allocation_no, storage_ref, treaty_ref, priority, rate_pct, remarks
		FROM qnm.emea_storage_allocation WHERE allocation_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAllocation
	for rows.Next() {
		var r EmeaStorageAllocation
		if err := rows.Scan(&r.AllocationNo, &r.StorageRef, &r.TreatyRef, &r.Priority, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageAllocationByStorageRef returns every emea storage allocation matching the storage ref.
func (s *Store) FindEmeaStorageAllocationByStorageRef(ctx context.Context, storageRef string) ([]EmeaStorageAllocation, error) {
	const q = `SELECT allocation_no, storage_ref, treaty_ref, priority, rate_pct, remarks
		FROM qnm.emea_storage_allocation WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAllocationByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAllocation
	for rows.Next() {
		var r EmeaStorageAllocation
		if err := rows.Scan(&r.AllocationNo, &r.StorageRef, &r.TreatyRef, &r.Priority, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageAllocationWithinAppetite2 reverses emea storage allocation for the monthly bordereau.
func IsEmeaStorageAllocationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAllocationWithinLimit loads emea storage allocation for sanction screening.
func IsEmeaStorageAllocationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAllocationWithinTolerance3 posts emea storage allocation for the quarter-end accrual.
func IsEmeaStorageAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAllocationWithinAuthority screens emea storage allocation after the broker amends the slip.
func IsEmeaStorageAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAllocationWithinAuthority2 loads emea storage allocation when the surveyor report arrives.
func IsEmeaStorageAllocationWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageAllocationByContactEmail returns every emea storage allocation matching the contact email.
func (s *Store) FindEmeaStorageAllocationByContactEmail(ctx context.Context, contactEmail string) ([]EmeaStorageAllocation, error) {
	const q = `SELECT allocation_no, storage_ref, treaty_ref, priority, rate_pct, remarks
		FROM qnm.emea_storage_allocation WHERE contact_email = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAllocationByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAllocation
	for rows.Next() {
		var r EmeaStorageAllocation
		if err := rows.Scan(&r.AllocationNo, &r.StorageRef, &r.TreatyRef, &r.Priority, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageAllocationWithinTolerance4 validates emea storage allocation for the nightly close.
func IsEmeaStorageAllocationWithinTolerance4(amount float64, ceiling float64) bool {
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

