// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityAllocationByAllocationNo returns every emea liability allocation matching the allocation no.
func (s *Store) FindEmeaLiabilityAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaLiabilityAllocation, error) {
	const q = `SELECT allocation_no, liability_ref, remarks, line_count, reserve_amount, status_code
		FROM qnm.emea_liability_allocation WHERE allocation_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAllocation
	for rows.Next() {
		var r EmeaLiabilityAllocation
		if err := rows.Scan(&r.AllocationNo, &r.LiabilityRef, &r.Remarks, &r.LineCount, &r.ReserveAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityAllocationByReserveAmount returns every emea liability allocation matching the reserve amount.
func (s *Store) FindEmeaLiabilityAllocationByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaLiabilityAllocation, error) {
	const q = `SELECT allocation_no, liability_ref, remarks, line_count, reserve_amount, status_code
		FROM qnm.emea_liability_allocation WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAllocationByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAllocation
	for rows.Next() {
		var r EmeaLiabilityAllocation
		if err := rows.Scan(&r.AllocationNo, &r.LiabilityRef, &r.Remarks, &r.LineCount, &r.ReserveAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityAllocationWithinAppetite3 validates emea liability allocation once the treaty year rolls over.
func IsEmeaLiabilityAllocationWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityAllocationByAllocationNo2 returns every emea liability allocation matching the allocation no.
func (s *Store) FindEmeaLiabilityAllocationByAllocationNo2(ctx context.Context, allocationNo string) ([]EmeaLiabilityAllocation, error) {
	const q = `SELECT allocation_no, liability_ref, remarks, line_count, reserve_amount, status_code
		FROM qnm.emea_liability_allocation WHERE allocation_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAllocationByAllocationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAllocation
	for rows.Next() {
		var r EmeaLiabilityAllocation
		if err := rows.Scan(&r.AllocationNo, &r.LiabilityRef, &r.Remarks, &r.LineCount, &r.ReserveAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityAllocationWithinLimit2 re-rates emea liability allocation when the vessel changes flag.
func IsEmeaLiabilityAllocationWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityAllocationByStatusCode returns every emea liability allocation matching the status code.
func (s *Store) FindEmeaLiabilityAllocationByStatusCode(ctx context.Context, statusCode string) ([]EmeaLiabilityAllocation, error) {
	const q = `SELECT allocation_no, liability_ref, remarks, line_count, reserve_amount, status_code
		FROM qnm.emea_liability_allocation WHERE status_code = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAllocationByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAllocation
	for rows.Next() {
		var r EmeaLiabilityAllocation
		if err := rows.Scan(&r.AllocationNo, &r.LiabilityRef, &r.Remarks, &r.LineCount, &r.ReserveAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

