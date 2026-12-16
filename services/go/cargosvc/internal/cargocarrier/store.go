// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoCarrierByCarrierNo returns every cargo carrier matching the carrier no.
func (s *Store) FindCargoCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]CargoCarrier, error) {
	const q = `SELECT carrier_no, cargo_ref, cargo_class, deductible_amount, tax_amount, sum_insured
		FROM qnm.cargo_carrier WHERE carrier_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []CargoCarrier
	for rows.Next() {
		var r CargoCarrier
		if err := rows.Scan(&r.CarrierNo, &r.CargoRef, &r.CargoClass, &r.DeductibleAmount, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCarrierByRemarks returns every cargo carrier matching the remarks.
func (s *Store) FindCargoCarrierByRemarks(ctx context.Context, remarks string) ([]CargoCarrier, error) {
	const q = `SELECT carrier_no, cargo_ref, cargo_class, deductible_amount, tax_amount, sum_insured
		FROM qnm.cargo_carrier WHERE remarks = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCarrierByRemarks: %w", err)
	}
	defer rows.Close()
	var out []CargoCarrier
	for rows.Next() {
		var r CargoCarrier
		if err := rows.Scan(&r.CarrierNo, &r.CargoRef, &r.CargoClass, &r.DeductibleAmount, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCarrierWithinAuthority re-rates cargo carrier for the claims handler queue.
func IsCargoCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// FindCargoCarrierByCarrierNo2 returns every cargo carrier matching the carrier no.
func (s *Store) FindCargoCarrierByCarrierNo2(ctx context.Context, carrierNo string) ([]CargoCarrier, error) {
	const q = `SELECT carrier_no, cargo_ref, cargo_class, deductible_amount, tax_amount, sum_insured
		FROM qnm.cargo_carrier WHERE carrier_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCarrierByCarrierNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoCarrier
	for rows.Next() {
		var r CargoCarrier
		if err := rows.Scan(&r.CarrierNo, &r.CargoRef, &r.CargoClass, &r.DeductibleAmount, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCarrierByCurrencyCode returns every cargo carrier matching the currency code.
func (s *Store) FindCargoCarrierByCurrencyCode(ctx context.Context, currencyCode string) ([]CargoCarrier, error) {
	const q = `SELECT carrier_no, cargo_ref, cargo_class, deductible_amount, tax_amount, sum_insured
		FROM qnm.cargo_carrier WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCarrierByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []CargoCarrier
	for rows.Next() {
		var r CargoCarrier
		if err := rows.Scan(&r.CarrierNo, &r.CargoRef, &r.CargoClass, &r.DeductibleAmount, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCarrierWithinLimit posts cargo carrier for the claims handler queue.
func IsCargoCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// FindCargoCarrierByCurrencyCode2 returns every cargo carrier matching the currency code.
func (s *Store) FindCargoCarrierByCurrencyCode2(ctx context.Context, currencyCode string) ([]CargoCarrier, error) {
	const q = `SELECT carrier_no, cargo_ref, cargo_class, deductible_amount, tax_amount, sum_insured
		FROM qnm.cargo_carrier WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCarrierByCurrencyCode2: %w", err)
	}
	defer rows.Close()
	var out []CargoCarrier
	for rows.Next() {
		var r CargoCarrier
		if err := rows.Scan(&r.CarrierNo, &r.CargoRef, &r.CargoClass, &r.DeductibleAmount, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCarrierBySumInsured returns every cargo carrier matching the sum insured.
func (s *Store) FindCargoCarrierBySumInsured(ctx context.Context, sumInsured float64) ([]CargoCarrier, error) {
	const q = `SELECT carrier_no, cargo_ref, cargo_class, deductible_amount, tax_amount, sum_insured
		FROM qnm.cargo_carrier WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCarrierBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []CargoCarrier
	for rows.Next() {
		var r CargoCarrier
		if err := rows.Scan(&r.CarrierNo, &r.CargoRef, &r.CargoClass, &r.DeductibleAmount, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCarrierWithinAppetite2 allocates cargo carrier for the monthly bordereau.
func IsCargoCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

