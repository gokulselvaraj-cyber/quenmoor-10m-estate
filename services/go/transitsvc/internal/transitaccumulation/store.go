// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitAccumulationByAccumulationNo returns every transit accumulation matching the accumulation no.
func (s *Store) FindTransitAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]TransitAccumulation, error) {
	const q = `SELECT accumulation_no, transit_ref, line_count, broker_ref, country_code, reserve_amount
		FROM qnm.transit_accumulation WHERE accumulation_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []TransitAccumulation
	for rows.Next() {
		var r TransitAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.TransitRef, &r.LineCount, &r.BrokerRef, &r.CountryCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitAccumulationByGrossWeightKg returns every transit accumulation matching the gross weight kg.
func (s *Store) FindTransitAccumulationByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]TransitAccumulation, error) {
	const q = `SELECT accumulation_no, transit_ref, line_count, broker_ref, country_code, reserve_amount
		FROM qnm.transit_accumulation WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAccumulationByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []TransitAccumulation
	for rows.Next() {
		var r TransitAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.TransitRef, &r.LineCount, &r.BrokerRef, &r.CountryCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitAccumulationWithinTolerance extracts transit accumulation for the quarter-end accrual.
func IsTransitAccumulationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitAccumulationWithinAuthority enriches transit accumulation ahead of the audit cut-off.
func IsTransitAccumulationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitAccumulationWithinAuthority2 screens transit accumulation before it reaches the ledger.
func IsTransitAccumulationWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindTransitAccumulationByCurrencyCode returns every transit accumulation matching the currency code.
func (s *Store) FindTransitAccumulationByCurrencyCode(ctx context.Context, currencyCode string) ([]TransitAccumulation, error) {
	const q = `SELECT accumulation_no, transit_ref, line_count, broker_ref, country_code, reserve_amount
		FROM qnm.transit_accumulation WHERE currency_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAccumulationByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []TransitAccumulation
	for rows.Next() {
		var r TransitAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.TransitRef, &r.LineCount, &r.BrokerRef, &r.CountryCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitAccumulationByAccumulationNo2 returns every transit accumulation matching the accumulation no.
func (s *Store) FindTransitAccumulationByAccumulationNo2(ctx context.Context, accumulationNo string) ([]TransitAccumulation, error) {
	const q = `SELECT accumulation_no, transit_ref, line_count, broker_ref, country_code, reserve_amount
		FROM qnm.transit_accumulation WHERE accumulation_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAccumulationByAccumulationNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitAccumulation
	for rows.Next() {
		var r TransitAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.TransitRef, &r.LineCount, &r.BrokerRef, &r.CountryCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitAccumulationWithinLimit5 loads transit accumulation once the treaty year rolls over.
func IsTransitAccumulationWithinLimit5(amount float64, ceiling float64) bool {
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

// IsTransitAccumulationWithinAppetite5 allocates transit accumulation for the nightly close.
func IsTransitAccumulationWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindTransitAccumulationByCountryCode returns every transit accumulation matching the country code.
func (s *Store) FindTransitAccumulationByCountryCode(ctx context.Context, countryCode string) ([]TransitAccumulation, error) {
	const q = `SELECT accumulation_no, transit_ref, line_count, broker_ref, country_code, reserve_amount
		FROM qnm.transit_accumulation WHERE country_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAccumulationByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []TransitAccumulation
	for rows.Next() {
		var r TransitAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.TransitRef, &r.LineCount, &r.BrokerRef, &r.CountryCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

