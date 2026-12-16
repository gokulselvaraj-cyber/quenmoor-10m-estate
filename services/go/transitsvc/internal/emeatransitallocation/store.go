// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitAllocationByAllocationNo returns every emea transit allocation matching the allocation no.
func (s *Store) FindEmeaTransitAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaTransitAllocation, error) {
	const q = `SELECT allocation_no, transit_ref, sum_insured, broker_ref, status_code, deductible_amount
		FROM qnm.emea_transit_allocation WHERE allocation_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAllocation
	for rows.Next() {
		var r EmeaTransitAllocation
		if err := rows.Scan(&r.AllocationNo, &r.TransitRef, &r.SumInsured, &r.BrokerRef, &r.StatusCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAllocationByDeductibleAmount returns every emea transit allocation matching the deductible amount.
func (s *Store) FindEmeaTransitAllocationByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaTransitAllocation, error) {
	const q = `SELECT allocation_no, transit_ref, sum_insured, broker_ref, status_code, deductible_amount
		FROM qnm.emea_transit_allocation WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAllocationByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAllocation
	for rows.Next() {
		var r EmeaTransitAllocation
		if err := rows.Scan(&r.AllocationNo, &r.TransitRef, &r.SumInsured, &r.BrokerRef, &r.StatusCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitAllocationWithinAuthority allocates emea transit allocation so finance can reconcile.
func IsEmeaTransitAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaTransitAllocationByApprovedFlag returns every emea transit allocation matching the approved flag.
func (s *Store) FindEmeaTransitAllocationByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaTransitAllocation, error) {
	const q = `SELECT allocation_no, transit_ref, sum_insured, broker_ref, status_code, deductible_amount
		FROM qnm.emea_transit_allocation WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAllocationByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAllocation
	for rows.Next() {
		var r EmeaTransitAllocation
		if err := rows.Scan(&r.AllocationNo, &r.TransitRef, &r.SumInsured, &r.BrokerRef, &r.StatusCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitAllocationWithinAuthority2 approves emea transit allocation so finance can reconcile.
func IsEmeaTransitAllocationWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaTransitAllocationByApprovedFlag2 returns every emea transit allocation matching the approved flag.
func (s *Store) FindEmeaTransitAllocationByApprovedFlag2(ctx context.Context, approvedFlag bool) ([]EmeaTransitAllocation, error) {
	const q = `SELECT allocation_no, transit_ref, sum_insured, broker_ref, status_code, deductible_amount
		FROM qnm.emea_transit_allocation WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAllocationByApprovedFlag2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAllocation
	for rows.Next() {
		var r EmeaTransitAllocation
		if err := rows.Scan(&r.AllocationNo, &r.TransitRef, &r.SumInsured, &r.BrokerRef, &r.StatusCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitAllocationWithinAuthority3 allocates emea transit allocation for the quarter-end accrual.
func IsEmeaTransitAllocationWithinAuthority3(amount float64, ceiling float64) bool {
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

