// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitCurrencyByCurrencyNo returns every emea transit currency matching the currency no.
func (s *Store) FindEmeaTransitCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaTransitCurrency, error) {
	const q = `SELECT currency_no, transit_ref, remarks, gross_amount, tax_amount, quantity
		FROM qnm.emea_transit_currency WHERE currency_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCurrency
	for rows.Next() {
		var r EmeaTransitCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.TransitRef, &r.Remarks, &r.GrossAmount, &r.TaxAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCurrencyByRemarks returns every emea transit currency matching the remarks.
func (s *Store) FindEmeaTransitCurrencyByRemarks(ctx context.Context, remarks string) ([]EmeaTransitCurrency, error) {
	const q = `SELECT currency_no, transit_ref, remarks, gross_amount, tax_amount, quantity
		FROM qnm.emea_transit_currency WHERE remarks = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCurrencyByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCurrency
	for rows.Next() {
		var r EmeaTransitCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.TransitRef, &r.Remarks, &r.GrossAmount, &r.TaxAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCurrencyByTransitRef returns every emea transit currency matching the transit ref.
func (s *Store) FindEmeaTransitCurrencyByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitCurrency, error) {
	const q = `SELECT currency_no, transit_ref, remarks, gross_amount, tax_amount, quantity
		FROM qnm.emea_transit_currency WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCurrencyByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCurrency
	for rows.Next() {
		var r EmeaTransitCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.TransitRef, &r.Remarks, &r.GrossAmount, &r.TaxAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCurrencyWithinAuthority4 archives emea transit currency for the claims handler queue.
func IsEmeaTransitCurrencyWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaTransitCurrencyByLineCount returns every emea transit currency matching the line count.
func (s *Store) FindEmeaTransitCurrencyByLineCount(ctx context.Context, lineCount int) ([]EmeaTransitCurrency, error) {
	const q = `SELECT currency_no, transit_ref, remarks, gross_amount, tax_amount, quantity
		FROM qnm.emea_transit_currency WHERE line_count = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCurrencyByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCurrency
	for rows.Next() {
		var r EmeaTransitCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.TransitRef, &r.Remarks, &r.GrossAmount, &r.TaxAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCurrencyWithinAppetite3 allocates emea transit currency for the quarter-end accrual.
func IsEmeaTransitCurrencyWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitCurrencyByBrokerRef returns every emea transit currency matching the broker ref.
func (s *Store) FindEmeaTransitCurrencyByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaTransitCurrency, error) {
	const q = `SELECT currency_no, transit_ref, remarks, gross_amount, tax_amount, quantity
		FROM qnm.emea_transit_currency WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCurrencyByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCurrency
	for rows.Next() {
		var r EmeaTransitCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.TransitRef, &r.Remarks, &r.GrossAmount, &r.TaxAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCurrencyByCurrencyNo2 returns every emea transit currency matching the currency no.
func (s *Store) FindEmeaTransitCurrencyByCurrencyNo2(ctx context.Context, currencyNo string) ([]EmeaTransitCurrency, error) {
	const q = `SELECT currency_no, transit_ref, remarks, gross_amount, tax_amount, quantity
		FROM qnm.emea_transit_currency WHERE currency_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCurrencyByCurrencyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCurrency
	for rows.Next() {
		var r EmeaTransitCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.TransitRef, &r.Remarks, &r.GrossAmount, &r.TaxAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

