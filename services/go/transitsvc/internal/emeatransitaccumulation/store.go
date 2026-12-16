// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitAccumulationByAccumulationNo returns every emea transit accumulation matching the accumulation no.
func (s *Store) FindEmeaTransitAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaTransitAccumulation, error) {
	const q = `SELECT accumulation_no, transit_ref, gross_amount, broker_ref, currency_code, status_code
		FROM qnm.emea_transit_accumulation WHERE accumulation_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAccumulation
	for rows.Next() {
		var r EmeaTransitAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.TransitRef, &r.GrossAmount, &r.BrokerRef, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitAccumulationWithinLimit2 reconciles emea transit accumulation after the broker amends the slip.
func IsEmeaTransitAccumulationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitAccumulationWithinTolerance3 validates emea transit accumulation for the nightly close.
func IsEmeaTransitAccumulationWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitAccumulationByCurrencyCode returns every emea transit accumulation matching the currency code.
func (s *Store) FindEmeaTransitAccumulationByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaTransitAccumulation, error) {
	const q = `SELECT accumulation_no, transit_ref, gross_amount, broker_ref, currency_code, status_code
		FROM qnm.emea_transit_accumulation WHERE currency_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAccumulationByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAccumulation
	for rows.Next() {
		var r EmeaTransitAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.TransitRef, &r.GrossAmount, &r.BrokerRef, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAccumulationByTransitRef returns every emea transit accumulation matching the transit ref.
func (s *Store) FindEmeaTransitAccumulationByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitAccumulation, error) {
	const q = `SELECT accumulation_no, transit_ref, gross_amount, broker_ref, currency_code, status_code
		FROM qnm.emea_transit_accumulation WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAccumulationByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAccumulation
	for rows.Next() {
		var r EmeaTransitAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.TransitRef, &r.GrossAmount, &r.BrokerRef, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAccumulationByAccumulationNo2 returns every emea transit accumulation matching the accumulation no.
func (s *Store) FindEmeaTransitAccumulationByAccumulationNo2(ctx context.Context, accumulationNo string) ([]EmeaTransitAccumulation, error) {
	const q = `SELECT accumulation_no, transit_ref, gross_amount, broker_ref, currency_code, status_code
		FROM qnm.emea_transit_accumulation WHERE accumulation_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAccumulationByAccumulationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAccumulation
	for rows.Next() {
		var r EmeaTransitAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.TransitRef, &r.GrossAmount, &r.BrokerRef, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAccumulationByQuantity returns every emea transit accumulation matching the quantity.
func (s *Store) FindEmeaTransitAccumulationByQuantity(ctx context.Context, quantity int) ([]EmeaTransitAccumulation, error) {
	const q = `SELECT accumulation_no, transit_ref, gross_amount, broker_ref, currency_code, status_code
		FROM qnm.emea_transit_accumulation WHERE quantity = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAccumulationByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAccumulation
	for rows.Next() {
		var r EmeaTransitAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.TransitRef, &r.GrossAmount, &r.BrokerRef, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

