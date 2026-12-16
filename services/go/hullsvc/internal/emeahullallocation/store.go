// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullAllocationByAllocationNo returns every emea hull allocation matching the allocation no.
func (s *Store) FindEmeaHullAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaHullAllocation, error) {
	const q = `SELECT allocation_no, hull_ref, created_by, country_code, status_code, cargo_class
		FROM qnm.emea_hull_allocation WHERE allocation_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAllocation
	for rows.Next() {
		var r EmeaHullAllocation
		if err := rows.Scan(&r.AllocationNo, &r.HullRef, &r.CreatedBy, &r.CountryCode, &r.StatusCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullAllocationByHullRef returns every emea hull allocation matching the hull ref.
func (s *Store) FindEmeaHullAllocationByHullRef(ctx context.Context, hullRef string) ([]EmeaHullAllocation, error) {
	const q = `SELECT allocation_no, hull_ref, created_by, country_code, status_code, cargo_class
		FROM qnm.emea_hull_allocation WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAllocationByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAllocation
	for rows.Next() {
		var r EmeaHullAllocation
		if err := rows.Scan(&r.AllocationNo, &r.HullRef, &r.CreatedBy, &r.CountryCode, &r.StatusCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullAllocationByInsuredName returns every emea hull allocation matching the insured name.
func (s *Store) FindEmeaHullAllocationByInsuredName(ctx context.Context, insuredName string) ([]EmeaHullAllocation, error) {
	const q = `SELECT allocation_no, hull_ref, created_by, country_code, status_code, cargo_class
		FROM qnm.emea_hull_allocation WHERE insured_name = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAllocationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAllocation
	for rows.Next() {
		var r EmeaHullAllocation
		if err := rows.Scan(&r.AllocationNo, &r.HullRef, &r.CreatedBy, &r.CountryCode, &r.StatusCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullAllocationWithinLimit2 flags emea hull allocation once the treaty year rolls over.
func IsEmeaHullAllocationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullAllocationWithinTolerance3 reports on emea hull allocation for the monthly bordereau.
func IsEmeaHullAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaHullAllocationWithinAppetite4 screens emea hull allocation for the quarter-end accrual.
func IsEmeaHullAllocationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaHullAllocationWithinTolerance4 reports on emea hull allocation for sanction screening.
func IsEmeaHullAllocationWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaHullAllocationWithinAppetite5 flags emea hull allocation before it reaches the ledger.
func IsEmeaHullAllocationWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaHullAllocationByAllocationNo2 returns every emea hull allocation matching the allocation no.
func (s *Store) FindEmeaHullAllocationByAllocationNo2(ctx context.Context, allocationNo string) ([]EmeaHullAllocation, error) {
	const q = `SELECT allocation_no, hull_ref, created_by, country_code, status_code, cargo_class
		FROM qnm.emea_hull_allocation WHERE allocation_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAllocationByAllocationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAllocation
	for rows.Next() {
		var r EmeaHullAllocation
		if err := rows.Scan(&r.AllocationNo, &r.HullRef, &r.CreatedBy, &r.CountryCode, &r.StatusCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

