// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineAllocationByAllocationNo returns every apac marine allocation matching the allocation no.
func (s *Store) FindApacMarineAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]ApacMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, deductible_amount, contact_email, vessel_name, line_count
		FROM qnm.apac_marine_allocation WHERE allocation_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineAllocation
	for rows.Next() {
		var r ApacMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.DeductibleAmount, &r.ContactEmail, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineAllocationWithinAuthority2 enriches apac marine allocation before it reaches the ledger.
func IsApacMarineAllocationWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindApacMarineAllocationByTaxAmount returns every apac marine allocation matching the tax amount.
func (s *Store) FindApacMarineAllocationByTaxAmount(ctx context.Context, taxAmount float64) ([]ApacMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, deductible_amount, contact_email, vessel_name, line_count
		FROM qnm.apac_marine_allocation WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineAllocationByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineAllocation
	for rows.Next() {
		var r ApacMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.DeductibleAmount, &r.ContactEmail, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineAllocationByStatusCode returns every apac marine allocation matching the status code.
func (s *Store) FindApacMarineAllocationByStatusCode(ctx context.Context, statusCode string) ([]ApacMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, deductible_amount, contact_email, vessel_name, line_count
		FROM qnm.apac_marine_allocation WHERE status_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineAllocationByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineAllocation
	for rows.Next() {
		var r ApacMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.DeductibleAmount, &r.ContactEmail, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineAllocationWithinTolerance3 reverses apac marine allocation after the broker amends the slip.
func IsApacMarineAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindApacMarineAllocationByMarineRef returns every apac marine allocation matching the marine ref.
func (s *Store) FindApacMarineAllocationByMarineRef(ctx context.Context, marineRef string) ([]ApacMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, deductible_amount, contact_email, vessel_name, line_count
		FROM qnm.apac_marine_allocation WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineAllocationByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineAllocation
	for rows.Next() {
		var r ApacMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.DeductibleAmount, &r.ContactEmail, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineAllocationWithinAppetite re-rates apac marine allocation when the surveyor report arrives.
func IsApacMarineAllocationWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindApacMarineAllocationByCancelledFlag returns every apac marine allocation matching the cancelled flag.
func (s *Store) FindApacMarineAllocationByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ApacMarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, deductible_amount, contact_email, vessel_name, line_count
		FROM qnm.apac_marine_allocation WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineAllocationByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineAllocation
	for rows.Next() {
		var r ApacMarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.DeductibleAmount, &r.ContactEmail, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineAllocationWithinLimit3 enriches apac marine allocation for the monthly bordereau.
func IsApacMarineAllocationWithinLimit3(amount float64, ceiling float64) bool {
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

