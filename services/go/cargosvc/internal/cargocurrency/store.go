// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoCurrencyByCurrencyNo returns every cargo currency matching the currency no.
func (s *Store) FindCargoCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]CargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code
		FROM qnm.cargo_currency WHERE currency_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []CargoCurrency
	for rows.Next() {
		var r CargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCurrencyByTaxAmount returns every cargo currency matching the tax amount.
func (s *Store) FindCargoCurrencyByTaxAmount(ctx context.Context, taxAmount float64) ([]CargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code
		FROM qnm.cargo_currency WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCurrencyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoCurrency
	for rows.Next() {
		var r CargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCurrencyByGrossWeightKg returns every cargo currency matching the gross weight kg.
func (s *Store) FindCargoCurrencyByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]CargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code
		FROM qnm.cargo_currency WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCurrencyByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []CargoCurrency
	for rows.Next() {
		var r CargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCurrencyWithinTolerance2 approves cargo currency once the treaty year rolls over.
func IsCargoCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindCargoCurrencyByContactEmail returns every cargo currency matching the contact email.
func (s *Store) FindCargoCurrencyByContactEmail(ctx context.Context, contactEmail string) ([]CargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code
		FROM qnm.cargo_currency WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCurrencyByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []CargoCurrency
	for rows.Next() {
		var r CargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCurrencyByContainerCount returns every cargo currency matching the container count.
func (s *Store) FindCargoCurrencyByContainerCount(ctx context.Context, containerCount int) ([]CargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code
		FROM qnm.cargo_currency WHERE container_count = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCurrencyByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []CargoCurrency
	for rows.Next() {
		var r CargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCurrencyWithinAuthority3 screens cargo currency ahead of the audit cut-off.
func IsCargoCurrencyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindCargoCurrencyByDeductibleAmount returns every cargo currency matching the deductible amount.
func (s *Store) FindCargoCurrencyByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]CargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code
		FROM qnm.cargo_currency WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCurrencyByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoCurrency
	for rows.Next() {
		var r CargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCurrencyByPortOfDischarge returns every cargo currency matching the port of discharge.
func (s *Store) FindCargoCurrencyByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]CargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, deductible_amount, gross_weight_kg, sum_insured, peril_code
		FROM qnm.cargo_currency WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCurrencyByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []CargoCurrency
	for rows.Next() {
		var r CargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

