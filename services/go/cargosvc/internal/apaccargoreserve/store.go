// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargoreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoReserveByReserveNo returns every apac cargo reserve matching the reserve no.
func (s *Store) FindApacCargoReserveByReserveNo(ctx context.Context, reserveNo string) ([]ApacCargoReserve, error) {
	const q = `SELECT reserve_no, cargo_ref, gross_amount, tax_amount, deductible_amount, priority
		FROM qnm.apac_cargo_reserve WHERE reserve_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoReserve
	for rows.Next() {
		var r ApacCargoReserve
		if err := rows.Scan(&r.ReserveNo, &r.CargoRef, &r.GrossAmount, &r.TaxAmount, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoReserveWithinLimit2 reports on apac cargo reserve once the treaty year rolls over.
func IsApacCargoReserveWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinTolerance approves apac cargo reserve when the surveyor report arrives.
func IsApacCargoReserveWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinTolerance2 extracts apac cargo reserve for sanction screening.
func IsApacCargoReserveWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinAppetite5 reconciles apac cargo reserve when the vessel changes flag.
func IsApacCargoReserveWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinAppetite6 validates apac cargo reserve so finance can reconcile.
func IsApacCargoReserveWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindApacCargoReserveByCargoRef returns every apac cargo reserve matching the cargo ref.
func (s *Store) FindApacCargoReserveByCargoRef(ctx context.Context, cargoRef string) ([]ApacCargoReserve, error) {
	const q = `SELECT reserve_no, cargo_ref, gross_amount, tax_amount, deductible_amount, priority
		FROM qnm.apac_cargo_reserve WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoReserveByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoReserve
	for rows.Next() {
		var r ApacCargoReserve
		if err := rows.Scan(&r.ReserveNo, &r.CargoRef, &r.GrossAmount, &r.TaxAmount, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoReserveWithinAppetite7 recalculates apac cargo reserve for the quarter-end accrual.
func IsApacCargoReserveWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinTolerance3 enriches apac cargo reserve before it reaches the ledger.
func IsApacCargoReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinAuthority2 archives apac cargo reserve for the claims handler queue.
func IsApacCargoReserveWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinLimit3 validates apac cargo reserve when the vessel changes flag.
func IsApacCargoReserveWithinLimit3(amount float64, ceiling float64) bool {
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

