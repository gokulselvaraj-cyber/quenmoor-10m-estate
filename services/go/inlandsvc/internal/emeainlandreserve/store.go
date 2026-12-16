// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandReserveByReserveNo returns every emea inland reserve matching the reserve no.
func (s *Store) FindEmeaInlandReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaInlandReserve, error) {
	const q = `SELECT reserve_no, inland_ref, reserve_amount, tax_amount, cargo_class, settlement_date
		FROM qnm.emea_inland_reserve WHERE reserve_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandReserve
	for rows.Next() {
		var r EmeaInlandReserve
		if err := rows.Scan(&r.ReserveNo, &r.InlandRef, &r.ReserveAmount, &r.TaxAmount, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandReserveWithinTolerance3 recalculates emea inland reserve once the treaty year rolls over.
func IsEmeaInlandReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinLimit5 reverses emea inland reserve when the vessel changes flag.
func IsEmeaInlandReserveWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinAuthority3 loads emea inland reserve for the quarter-end accrual.
func IsEmeaInlandReserveWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandReserveByReserveAmount returns every emea inland reserve matching the reserve amount.
func (s *Store) FindEmeaInlandReserveByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaInlandReserve, error) {
	const q = `SELECT reserve_no, inland_ref, reserve_amount, tax_amount, cargo_class, settlement_date
		FROM qnm.emea_inland_reserve WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandReserveByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandReserve
	for rows.Next() {
		var r EmeaInlandReserve
		if err := rows.Scan(&r.ReserveNo, &r.InlandRef, &r.ReserveAmount, &r.TaxAmount, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandReserveWithinLimit6 reports on emea inland reserve when the surveyor report arrives.
func IsEmeaInlandReserveWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinAppetite4 loads emea inland reserve before it reaches the ledger.
func IsEmeaInlandReserveWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinLimit7 screens emea inland reserve for the nightly close.
func IsEmeaInlandReserveWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinAppetite5 validates emea inland reserve so finance can reconcile.
func IsEmeaInlandReserveWithinAppetite5(amount float64, ceiling float64) bool {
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

