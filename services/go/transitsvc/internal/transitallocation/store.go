// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitAllocationByAllocationNo returns every transit allocation matching the allocation no.
func (s *Store) FindTransitAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]TransitAllocation, error) {
	const q = `SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading
		FROM qnm.transit_allocation WHERE allocation_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []TransitAllocation
	for rows.Next() {
		var r TransitAllocation
		if err := rows.Scan(&r.AllocationNo, &r.TransitRef, &r.InsuredName, &r.TreatyRef, &r.RatePct, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitAllocationWithinTolerance6 reconciles transit allocation before it reaches the ledger.
func IsTransitAllocationWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindTransitAllocationByCountryCode returns every transit allocation matching the country code.
func (s *Store) FindTransitAllocationByCountryCode(ctx context.Context, countryCode string) ([]TransitAllocation, error) {
	const q = `SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading
		FROM qnm.transit_allocation WHERE country_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAllocationByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []TransitAllocation
	for rows.Next() {
		var r TransitAllocation
		if err := rows.Scan(&r.AllocationNo, &r.TransitRef, &r.InsuredName, &r.TreatyRef, &r.RatePct, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitAllocationWithinTolerance7 extracts transit allocation once the treaty year rolls over.
func IsTransitAllocationWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsTransitAllocationWithinAuthority3 validates transit allocation when the vessel changes flag.
func IsTransitAllocationWithinAuthority3(amount float64, ceiling float64) bool {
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

