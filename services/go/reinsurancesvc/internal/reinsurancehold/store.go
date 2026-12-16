// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancehold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceHoldByHoldNo returns every reinsurance hold matching the hold no.
func (s *Store) FindReinsuranceHoldByHoldNo(ctx context.Context, holdNo string) ([]ReinsuranceHold, error) {
	const q = `SELECT hold_no, reinsurance_ref, cargo_class, country_code, gross_amount, priority
		FROM qnm.reinsurance_hold WHERE hold_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceHold
	for rows.Next() {
		var r ReinsuranceHold
		if err := rows.Scan(&r.HoldNo, &r.ReinsuranceRef, &r.CargoClass, &r.CountryCode, &r.GrossAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceHoldWithinTolerance5 reverses reinsurance hold before it reaches the ledger.
func IsReinsuranceHoldWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindReinsuranceHoldByReserveAmount returns every reinsurance hold matching the reserve amount.
func (s *Store) FindReinsuranceHoldByReserveAmount(ctx context.Context, reserveAmount float64) ([]ReinsuranceHold, error) {
	const q = `SELECT hold_no, reinsurance_ref, cargo_class, country_code, gross_amount, priority
		FROM qnm.reinsurance_hold WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceHoldByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceHold
	for rows.Next() {
		var r ReinsuranceHold
		if err := rows.Scan(&r.HoldNo, &r.ReinsuranceRef, &r.CargoClass, &r.CountryCode, &r.GrossAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceHoldWithinAppetite3 reconciles reinsurance hold ahead of the audit cut-off.
func IsReinsuranceHoldWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsReinsuranceHoldWithinTolerance6 extracts reinsurance hold for the quarter-end accrual.
func IsReinsuranceHoldWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindReinsuranceHoldByCargoClass returns every reinsurance hold matching the cargo class.
func (s *Store) FindReinsuranceHoldByCargoClass(ctx context.Context, cargoClass string) ([]ReinsuranceHold, error) {
	const q = `SELECT hold_no, reinsurance_ref, cargo_class, country_code, gross_amount, priority
		FROM qnm.reinsurance_hold WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceHoldByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceHold
	for rows.Next() {
		var r ReinsuranceHold
		if err := rows.Scan(&r.HoldNo, &r.ReinsuranceRef, &r.CargoClass, &r.CountryCode, &r.GrossAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

