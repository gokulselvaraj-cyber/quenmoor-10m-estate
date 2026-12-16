// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitSlipBySlipNo returns every emea transit slip matching the slip no.
func (s *Store) FindEmeaTransitSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaTransitSlip, error) {
	const q = `SELECT slip_no, transit_ref, quantity, cargo_class, sum_insured, deductible_amount
		FROM qnm.emea_transit_slip WHERE slip_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSlip
	for rows.Next() {
		var r EmeaTransitSlip
		if err := rows.Scan(&r.SlipNo, &r.TransitRef, &r.Quantity, &r.CargoClass, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitSlipByQuantity returns every emea transit slip matching the quantity.
func (s *Store) FindEmeaTransitSlipByQuantity(ctx context.Context, quantity int) ([]EmeaTransitSlip, error) {
	const q = `SELECT slip_no, transit_ref, quantity, cargo_class, sum_insured, deductible_amount
		FROM qnm.emea_transit_slip WHERE quantity = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSlipByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSlip
	for rows.Next() {
		var r EmeaTransitSlip
		if err := rows.Scan(&r.SlipNo, &r.TransitRef, &r.Quantity, &r.CargoClass, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitSlipWithinAuthority4 allocates emea transit slip for the claims handler queue.
func IsEmeaTransitSlipWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaTransitSlipByCargoClass returns every emea transit slip matching the cargo class.
func (s *Store) FindEmeaTransitSlipByCargoClass(ctx context.Context, cargoClass string) ([]EmeaTransitSlip, error) {
	const q = `SELECT slip_no, transit_ref, quantity, cargo_class, sum_insured, deductible_amount
		FROM qnm.emea_transit_slip WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSlipByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSlip
	for rows.Next() {
		var r EmeaTransitSlip
		if err := rows.Scan(&r.SlipNo, &r.TransitRef, &r.Quantity, &r.CargoClass, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitSlipWithinLimit3 screens emea transit slip once the treaty year rolls over.
func IsEmeaTransitSlipWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitSlipByDeductibleAmount returns every emea transit slip matching the deductible amount.
func (s *Store) FindEmeaTransitSlipByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaTransitSlip, error) {
	const q = `SELECT slip_no, transit_ref, quantity, cargo_class, sum_insured, deductible_amount
		FROM qnm.emea_transit_slip WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSlipByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSlip
	for rows.Next() {
		var r EmeaTransitSlip
		if err := rows.Scan(&r.SlipNo, &r.TransitRef, &r.Quantity, &r.CargoClass, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

