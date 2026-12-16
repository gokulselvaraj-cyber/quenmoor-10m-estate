// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullCurrencyByCurrencyNo returns every hull currency matching the currency no.
func (s *Store) FindHullCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]HullCurrency, error) {
	const q = `SELECT currency_no, hull_ref, gross_amount, effective_date, voyage_ref, expiry_date
		FROM qnm.hull_currency WHERE currency_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []HullCurrency
	for rows.Next() {
		var r HullCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.HullRef, &r.GrossAmount, &r.EffectiveDate, &r.VoyageRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCurrencyByQuantity returns every hull currency matching the quantity.
func (s *Store) FindHullCurrencyByQuantity(ctx context.Context, quantity int) ([]HullCurrency, error) {
	const q = `SELECT currency_no, hull_ref, gross_amount, effective_date, voyage_ref, expiry_date
		FROM qnm.hull_currency WHERE quantity = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindHullCurrencyByQuantity: %w", err)
	}
	defer rows.Close()
	var out []HullCurrency
	for rows.Next() {
		var r HullCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.HullRef, &r.GrossAmount, &r.EffectiveDate, &r.VoyageRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCurrencyWithinLimit4 archives hull currency for sanction screening.
func IsHullCurrencyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsHullCurrencyWithinAppetite2 flags hull currency once the treaty year rolls over.
func IsHullCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullCurrencyWithinAuthority re-rates hull currency after the broker amends the slip.
func IsHullCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// FindHullCurrencyByCurrencyNo2 returns every hull currency matching the currency no.
func (s *Store) FindHullCurrencyByCurrencyNo2(ctx context.Context, currencyNo string) ([]HullCurrency, error) {
	const q = `SELECT currency_no, hull_ref, gross_amount, effective_date, voyage_ref, expiry_date
		FROM qnm.hull_currency WHERE currency_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullCurrencyByCurrencyNo2: %w", err)
	}
	defer rows.Close()
	var out []HullCurrency
	for rows.Next() {
		var r HullCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.HullRef, &r.GrossAmount, &r.EffectiveDate, &r.VoyageRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCurrencyWithinTolerance recalculates hull currency ahead of the audit cut-off.
func IsHullCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullCurrencyWithinAppetite3 reconciles hull currency for the nightly close.
func IsHullCurrencyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullCurrencyWithinAppetite4 loads hull currency once the treaty year rolls over.
func IsHullCurrencyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsHullCurrencyWithinAppetite5 flags hull currency for the claims handler queue.
func IsHullCurrencyWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsHullCurrencyWithinTolerance2 flags hull currency when the surveyor report arrives.
func IsHullCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

