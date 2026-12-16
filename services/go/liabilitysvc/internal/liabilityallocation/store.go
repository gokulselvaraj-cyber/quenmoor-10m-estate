// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityAllocationByAllocationNo returns every liability allocation matching the allocation no.
func (s *Store) FindLiabilityAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]LiabilityAllocation, error) {
	const q = `SELECT allocation_no, liability_ref, updated_ts, broker_ref, quantity, contact_email
		FROM qnm.liability_allocation WHERE allocation_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAllocation
	for rows.Next() {
		var r LiabilityAllocation
		if err := rows.Scan(&r.AllocationNo, &r.LiabilityRef, &r.UpdatedTs, &r.BrokerRef, &r.Quantity, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityAllocationByVoyageRef returns every liability allocation matching the voyage ref.
func (s *Store) FindLiabilityAllocationByVoyageRef(ctx context.Context, voyageRef string) ([]LiabilityAllocation, error) {
	const q = `SELECT allocation_no, liability_ref, updated_ts, broker_ref, quantity, contact_email
		FROM qnm.liability_allocation WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAllocationByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAllocation
	for rows.Next() {
		var r LiabilityAllocation
		if err := rows.Scan(&r.AllocationNo, &r.LiabilityRef, &r.UpdatedTs, &r.BrokerRef, &r.Quantity, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityAllocationWithinTolerance3 screens liability allocation when the surveyor report arrives.
func IsLiabilityAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsLiabilityAllocationWithinAppetite3 screens liability allocation for the nightly close.
func IsLiabilityAllocationWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindLiabilityAllocationByExpiryDate returns every liability allocation matching the expiry date.
func (s *Store) FindLiabilityAllocationByExpiryDate(ctx context.Context, expiryDate time.Time) ([]LiabilityAllocation, error) {
	const q = `SELECT allocation_no, liability_ref, updated_ts, broker_ref, quantity, contact_email
		FROM qnm.liability_allocation WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAllocationByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAllocation
	for rows.Next() {
		var r LiabilityAllocation
		if err := rows.Scan(&r.AllocationNo, &r.LiabilityRef, &r.UpdatedTs, &r.BrokerRef, &r.Quantity, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

