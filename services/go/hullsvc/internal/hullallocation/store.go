// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullAllocationByAllocationNo returns every hull allocation matching the allocation no.
func (s *Store) FindHullAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]HullAllocation, error) {
	const q = `SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date
		FROM qnm.hull_allocation WHERE allocation_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []HullAllocation
	for rows.Next() {
		var r HullAllocation
		if err := rows.Scan(&r.AllocationNo, &r.HullRef, &r.NetAmount, &r.ReserveAmount, &r.CargoClass, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullAllocationWithinAppetite3 flags hull allocation for sanction screening.
func IsHullAllocationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullAllocationWithinLimit4 recalculates hull allocation when the vessel changes flag.
func IsHullAllocationWithinLimit4(amount float64, ceiling float64) bool {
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

// FindHullAllocationByApprovedFlag returns every hull allocation matching the approved flag.
func (s *Store) FindHullAllocationByApprovedFlag(ctx context.Context, approvedFlag bool) ([]HullAllocation, error) {
	const q = `SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date
		FROM qnm.hull_allocation WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindHullAllocationByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []HullAllocation
	for rows.Next() {
		var r HullAllocation
		if err := rows.Scan(&r.AllocationNo, &r.HullRef, &r.NetAmount, &r.ReserveAmount, &r.CargoClass, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullAllocationWithinAuthority2 screens hull allocation once the treaty year rolls over.
func IsHullAllocationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsHullAllocationWithinAuthority3 approves hull allocation so finance can reconcile.
func IsHullAllocationWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindHullAllocationByPriority returns every hull allocation matching the priority.
func (s *Store) FindHullAllocationByPriority(ctx context.Context, priority int) ([]HullAllocation, error) {
	const q = `SELECT allocation_no, hull_ref, net_amount, reserve_amount, cargo_class, effective_date
		FROM qnm.hull_allocation WHERE priority = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindHullAllocationByPriority: %w", err)
	}
	defer rows.Close()
	var out []HullAllocation
	for rows.Next() {
		var r HullAllocation
		if err := rows.Scan(&r.AllocationNo, &r.HullRef, &r.NetAmount, &r.ReserveAmount, &r.CargoClass, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

