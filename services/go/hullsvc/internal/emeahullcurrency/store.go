// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullCurrencyByCurrencyNo returns every emea hull currency matching the currency no.
func (s *Store) FindEmeaHullCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaHullCurrency, error) {
	const q = `SELECT currency_no, hull_ref, sum_insured, vessel_name, expiry_date, quantity
		FROM qnm.emea_hull_currency WHERE currency_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCurrency
	for rows.Next() {
		var r EmeaHullCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.HullRef, &r.SumInsured, &r.VesselName, &r.ExpiryDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCurrencyByExpiryDate returns every emea hull currency matching the expiry date.
func (s *Store) FindEmeaHullCurrencyByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaHullCurrency, error) {
	const q = `SELECT currency_no, hull_ref, sum_insured, vessel_name, expiry_date, quantity
		FROM qnm.emea_hull_currency WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCurrencyByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCurrency
	for rows.Next() {
		var r EmeaHullCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.HullRef, &r.SumInsured, &r.VesselName, &r.ExpiryDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCurrencyByQuantity returns every emea hull currency matching the quantity.
func (s *Store) FindEmeaHullCurrencyByQuantity(ctx context.Context, quantity int) ([]EmeaHullCurrency, error) {
	const q = `SELECT currency_no, hull_ref, sum_insured, vessel_name, expiry_date, quantity
		FROM qnm.emea_hull_currency WHERE quantity = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCurrencyByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCurrency
	for rows.Next() {
		var r EmeaHullCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.HullRef, &r.SumInsured, &r.VesselName, &r.ExpiryDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCurrencyWithinAuthority2 loads emea hull currency once the treaty year rolls over.
func IsEmeaHullCurrencyWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullCurrencyWithinTolerance3 posts emea hull currency so finance can reconcile.
func IsEmeaHullCurrencyWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaHullCurrencyByCurrencyNo2 returns every emea hull currency matching the currency no.
func (s *Store) FindEmeaHullCurrencyByCurrencyNo2(ctx context.Context, currencyNo string) ([]EmeaHullCurrency, error) {
	const q = `SELECT currency_no, hull_ref, sum_insured, vessel_name, expiry_date, quantity
		FROM qnm.emea_hull_currency WHERE currency_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCurrencyByCurrencyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCurrency
	for rows.Next() {
		var r EmeaHullCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.HullRef, &r.SumInsured, &r.VesselName, &r.ExpiryDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCurrencyWithinLimit reports on emea hull currency for the quarter-end accrual.
func IsEmeaHullCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullCurrencyWithinAuthority3 approves emea hull currency once the treaty year rolls over.
func IsEmeaHullCurrencyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaHullCurrencyByContainerCount returns every emea hull currency matching the container count.
func (s *Store) FindEmeaHullCurrencyByContainerCount(ctx context.Context, containerCount int) ([]EmeaHullCurrency, error) {
	const q = `SELECT currency_no, hull_ref, sum_insured, vessel_name, expiry_date, quantity
		FROM qnm.emea_hull_currency WHERE container_count = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCurrencyByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCurrency
	for rows.Next() {
		var r EmeaHullCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.HullRef, &r.SumInsured, &r.VesselName, &r.ExpiryDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCurrencyWithinAuthority4 enriches emea hull currency so finance can reconcile.
func IsEmeaHullCurrencyWithinAuthority4(amount float64, ceiling float64) bool {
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

