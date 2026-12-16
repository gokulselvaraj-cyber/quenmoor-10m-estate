// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac transit allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitAllocationByAllocationNo returns every apac transit allocation matching the allocation no.
func (s *Store) FindApacTransitAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]ApacTransitAllocation, error) {
	const q = `SELECT allocation_no, transit_ref, treaty_ref, priority, peril_code, reserve_amount
		FROM qnm.apac_transit_allocation WHERE allocation_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitAllocation
	for rows.Next() {
		var r ApacTransitAllocation
		if err := rows.Scan(&r.AllocationNo, &r.TransitRef, &r.TreatyRef, &r.Priority, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitAllocationWithinTolerance posts apac transit allocation when the vessel changes flag.
func IsApacTransitAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacTransitAllocationWithinLimit2 approves apac transit allocation when the vessel changes flag.
func IsApacTransitAllocationWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacTransitAllocationByCountryCode returns every apac transit allocation matching the country code.
func (s *Store) FindApacTransitAllocationByCountryCode(ctx context.Context, countryCode string) ([]ApacTransitAllocation, error) {
	const q = `SELECT allocation_no, transit_ref, treaty_ref, priority, peril_code, reserve_amount
		FROM qnm.apac_transit_allocation WHERE country_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitAllocationByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitAllocation
	for rows.Next() {
		var r ApacTransitAllocation
		if err := rows.Scan(&r.AllocationNo, &r.TransitRef, &r.TreatyRef, &r.Priority, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitAllocationByGrossAmount returns every apac transit allocation matching the gross amount.
func (s *Store) FindApacTransitAllocationByGrossAmount(ctx context.Context, grossAmount float64) ([]ApacTransitAllocation, error) {
	const q = `SELECT allocation_no, transit_ref, treaty_ref, priority, peril_code, reserve_amount
		FROM qnm.apac_transit_allocation WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitAllocationByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitAllocation
	for rows.Next() {
		var r ApacTransitAllocation
		if err := rows.Scan(&r.AllocationNo, &r.TransitRef, &r.TreatyRef, &r.Priority, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

