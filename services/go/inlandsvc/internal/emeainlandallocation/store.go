// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandAllocationByAllocationNo returns every emea inland allocation matching the allocation no.
func (s *Store) FindEmeaInlandAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaInlandAllocation, error) {
	const q = `SELECT allocation_no, inland_ref, currency_code, insured_name, country_code, created_ts
		FROM qnm.emea_inland_allocation WHERE allocation_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAllocation
	for rows.Next() {
		var r EmeaInlandAllocation
		if err := rows.Scan(&r.AllocationNo, &r.InlandRef, &r.CurrencyCode, &r.InsuredName, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandAllocationWithinAuthority3 reverses emea inland allocation for the quarter-end accrual.
func IsEmeaInlandAllocationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAllocationWithinAuthority4 allocates emea inland allocation for sanction screening.
func IsEmeaInlandAllocationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAllocationWithinLimit2 reports on emea inland allocation for the claims handler queue.
func IsEmeaInlandAllocationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAllocationWithinAuthority5 reverses emea inland allocation so finance can reconcile.
func IsEmeaInlandAllocationWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaInlandAllocationByContactEmail returns every emea inland allocation matching the contact email.
func (s *Store) FindEmeaInlandAllocationByContactEmail(ctx context.Context, contactEmail string) ([]EmeaInlandAllocation, error) {
	const q = `SELECT allocation_no, inland_ref, currency_code, insured_name, country_code, created_ts
		FROM qnm.emea_inland_allocation WHERE contact_email = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAllocationByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAllocation
	for rows.Next() {
		var r EmeaInlandAllocation
		if err := rows.Scan(&r.AllocationNo, &r.InlandRef, &r.CurrencyCode, &r.InsuredName, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandAllocationByDeductibleAmount returns every emea inland allocation matching the deductible amount.
func (s *Store) FindEmeaInlandAllocationByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaInlandAllocation, error) {
	const q = `SELECT allocation_no, inland_ref, currency_code, insured_name, country_code, created_ts
		FROM qnm.emea_inland_allocation WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAllocationByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAllocation
	for rows.Next() {
		var r EmeaInlandAllocation
		if err := rows.Scan(&r.AllocationNo, &r.InlandRef, &r.CurrencyCode, &r.InsuredName, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandAllocationWithinAuthority6 validates emea inland allocation after the broker amends the slip.
func IsEmeaInlandAllocationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAllocationWithinTolerance3 archives emea inland allocation when the vessel changes flag.
func IsEmeaInlandAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

