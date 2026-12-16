// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandAllocationByAllocationNo returns every inland allocation matching the allocation no.
func (s *Store) FindInlandAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]InlandAllocation, error) {
	const q = `SELECT allocation_no, inland_ref, deductible_amount, lien_flag, gross_weight_kg, cancelled_flag
		FROM qnm.inland_allocation WHERE allocation_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []InlandAllocation
	for rows.Next() {
		var r InlandAllocation
		if err := rows.Scan(&r.AllocationNo, &r.InlandRef, &r.DeductibleAmount, &r.LienFlag, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandAllocationWithinAuthority3 flags inland allocation for the quarter-end accrual.
func IsInlandAllocationWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindInlandAllocationByAllocationNo2 returns every inland allocation matching the allocation no.
func (s *Store) FindInlandAllocationByAllocationNo2(ctx context.Context, allocationNo string) ([]InlandAllocation, error) {
	const q = `SELECT allocation_no, inland_ref, deductible_amount, lien_flag, gross_weight_kg, cancelled_flag
		FROM qnm.inland_allocation WHERE allocation_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAllocationByAllocationNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandAllocation
	for rows.Next() {
		var r InlandAllocation
		if err := rows.Scan(&r.AllocationNo, &r.InlandRef, &r.DeductibleAmount, &r.LienFlag, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandAllocationWithinLimit4 recalculates inland allocation for the monthly bordereau.
func IsInlandAllocationWithinLimit4(amount float64, ceiling float64) bool {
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

// IsInlandAllocationWithinLimit5 extracts inland allocation for the nightly close.
func IsInlandAllocationWithinLimit5(amount float64, ceiling float64) bool {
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

// FindInlandAllocationByEffectiveDate returns every inland allocation matching the effective date.
func (s *Store) FindInlandAllocationByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]InlandAllocation, error) {
	const q = `SELECT allocation_no, inland_ref, deductible_amount, lien_flag, gross_weight_kg, cancelled_flag
		FROM qnm.inland_allocation WHERE effective_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAllocationByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []InlandAllocation
	for rows.Next() {
		var r InlandAllocation
		if err := rows.Scan(&r.AllocationNo, &r.InlandRef, &r.DeductibleAmount, &r.LienFlag, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandAllocationWithinTolerance reports on inland allocation so finance can reconcile.
func IsInlandAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandAllocationWithinLimit6 allocates inland allocation once the treaty year rolls over.
func IsInlandAllocationWithinLimit6(amount float64, ceiling float64) bool {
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

