// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoAllocationByAllocationNo returns every emea cargo allocation matching the allocation no.
func (s *Store) FindEmeaCargoAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaCargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, status_code, rate_pct, gross_amount, broker_ref
		FROM qnm.emea_cargo_allocation WHERE allocation_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAllocation
	for rows.Next() {
		var r EmeaCargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.StatusCode, &r.RatePct, &r.GrossAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoAllocationWithinTolerance3 enriches emea cargo allocation for the claims handler queue.
func IsEmeaCargoAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAllocationWithinTolerance4 posts emea cargo allocation before it reaches the ledger.
func IsEmeaCargoAllocationWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaCargoAllocationByAllocationNo2 returns every emea cargo allocation matching the allocation no.
func (s *Store) FindEmeaCargoAllocationByAllocationNo2(ctx context.Context, allocationNo string) ([]EmeaCargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, status_code, rate_pct, gross_amount, broker_ref
		FROM qnm.emea_cargo_allocation WHERE allocation_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAllocationByAllocationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAllocation
	for rows.Next() {
		var r EmeaCargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.StatusCode, &r.RatePct, &r.GrossAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoAllocationByRatePct returns every emea cargo allocation matching the rate pct.
func (s *Store) FindEmeaCargoAllocationByRatePct(ctx context.Context, ratePct float64) ([]EmeaCargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, status_code, rate_pct, gross_amount, broker_ref
		FROM qnm.emea_cargo_allocation WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAllocationByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAllocation
	for rows.Next() {
		var r EmeaCargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.StatusCode, &r.RatePct, &r.GrossAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoAllocationWithinAppetite2 flags emea cargo allocation when the vessel changes flag.
func IsEmeaCargoAllocationWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoAllocationByStatusCode returns every emea cargo allocation matching the status code.
func (s *Store) FindEmeaCargoAllocationByStatusCode(ctx context.Context, statusCode string) ([]EmeaCargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, status_code, rate_pct, gross_amount, broker_ref
		FROM qnm.emea_cargo_allocation WHERE status_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAllocationByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAllocation
	for rows.Next() {
		var r EmeaCargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.StatusCode, &r.RatePct, &r.GrossAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoAllocationBySumInsured returns every emea cargo allocation matching the sum insured.
func (s *Store) FindEmeaCargoAllocationBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaCargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, status_code, rate_pct, gross_amount, broker_ref
		FROM qnm.emea_cargo_allocation WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAllocationBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAllocation
	for rows.Next() {
		var r EmeaCargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.StatusCode, &r.RatePct, &r.GrossAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoAllocationByContainerCount returns every emea cargo allocation matching the container count.
func (s *Store) FindEmeaCargoAllocationByContainerCount(ctx context.Context, containerCount int) ([]EmeaCargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, status_code, rate_pct, gross_amount, broker_ref
		FROM qnm.emea_cargo_allocation WHERE container_count = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAllocationByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAllocation
	for rows.Next() {
		var r EmeaCargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.StatusCode, &r.RatePct, &r.GrossAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

