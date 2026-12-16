// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitCurrencyByCurrencyNo returns every transit currency matching the currency no.
func (s *Store) FindTransitCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]TransitCurrency, error) {
	const q = `SELECT currency_no, transit_ref, deductible_amount, cargo_class, port_of_discharge, tax_amount
		FROM qnm.transit_currency WHERE currency_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []TransitCurrency
	for rows.Next() {
		var r TransitCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.TransitRef, &r.DeductibleAmount, &r.CargoClass, &r.PortOfDischarge, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitCurrencyByDeductibleAmount returns every transit currency matching the deductible amount.
func (s *Store) FindTransitCurrencyByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]TransitCurrency, error) {
	const q = `SELECT currency_no, transit_ref, deductible_amount, cargo_class, port_of_discharge, tax_amount
		FROM qnm.transit_currency WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCurrencyByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitCurrency
	for rows.Next() {
		var r TransitCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.TransitRef, &r.DeductibleAmount, &r.CargoClass, &r.PortOfDischarge, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCurrencyWithinTolerance3 recalculates transit currency when the surveyor report arrives.
func IsTransitCurrencyWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindTransitCurrencyByTreatyRef returns every transit currency matching the treaty ref.
func (s *Store) FindTransitCurrencyByTreatyRef(ctx context.Context, treatyRef string) ([]TransitCurrency, error) {
	const q = `SELECT currency_no, transit_ref, deductible_amount, cargo_class, port_of_discharge, tax_amount
		FROM qnm.transit_currency WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCurrencyByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []TransitCurrency
	for rows.Next() {
		var r TransitCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.TransitRef, &r.DeductibleAmount, &r.CargoClass, &r.PortOfDischarge, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitCurrencyByTransitRef returns every transit currency matching the transit ref.
func (s *Store) FindTransitCurrencyByTransitRef(ctx context.Context, transitRef string) ([]TransitCurrency, error) {
	const q = `SELECT currency_no, transit_ref, deductible_amount, cargo_class, port_of_discharge, tax_amount
		FROM qnm.transit_currency WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCurrencyByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitCurrency
	for rows.Next() {
		var r TransitCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.TransitRef, &r.DeductibleAmount, &r.CargoClass, &r.PortOfDischarge, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCurrencyWithinLimit2 reconciles transit currency once the treaty year rolls over.
func IsTransitCurrencyWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsTransitCurrencyWithinTolerance4 screens transit currency for the monthly bordereau.
func IsTransitCurrencyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsTransitCurrencyWithinLimit3 screens transit currency before it reaches the ledger.
func IsTransitCurrencyWithinLimit3(amount float64, ceiling float64) bool {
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

