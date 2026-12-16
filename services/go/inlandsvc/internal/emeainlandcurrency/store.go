// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandCurrencyByCurrencyNo returns every emea inland currency matching the currency no.
func (s *Store) FindEmeaInlandCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaInlandCurrency, error) {
	const q = `SELECT currency_no, inland_ref, created_ts, updated_ts, cancelled_flag, status_code
		FROM qnm.emea_inland_currency WHERE currency_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCurrency
	for rows.Next() {
		var r EmeaInlandCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.InlandRef, &r.CreatedTs, &r.UpdatedTs, &r.CancelledFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandCurrencyWithinTolerance3 reports on emea inland currency when the vessel changes flag.
func IsEmeaInlandCurrencyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCurrencyWithinTolerance4 screens emea inland currency ahead of the audit cut-off.
func IsEmeaInlandCurrencyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCurrencyWithinTolerance5 extracts emea inland currency once the treaty year rolls over.
func IsEmeaInlandCurrencyWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCurrencyWithinLimit4 allocates emea inland currency for the nightly close.
func IsEmeaInlandCurrencyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCurrencyWithinAuthority3 posts emea inland currency for the claims handler queue.
func IsEmeaInlandCurrencyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandCurrencyByInlandRef returns every emea inland currency matching the inland ref.
func (s *Store) FindEmeaInlandCurrencyByInlandRef(ctx context.Context, inlandRef string) ([]EmeaInlandCurrency, error) {
	const q = `SELECT currency_no, inland_ref, created_ts, updated_ts, cancelled_flag, status_code
		FROM qnm.emea_inland_currency WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCurrencyByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCurrency
	for rows.Next() {
		var r EmeaInlandCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.InlandRef, &r.CreatedTs, &r.UpdatedTs, &r.CancelledFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCurrencyByCancelledFlag returns every emea inland currency matching the cancelled flag.
func (s *Store) FindEmeaInlandCurrencyByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaInlandCurrency, error) {
	const q = `SELECT currency_no, inland_ref, created_ts, updated_ts, cancelled_flag, status_code
		FROM qnm.emea_inland_currency WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCurrencyByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCurrency
	for rows.Next() {
		var r EmeaInlandCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.InlandRef, &r.CreatedTs, &r.UpdatedTs, &r.CancelledFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

