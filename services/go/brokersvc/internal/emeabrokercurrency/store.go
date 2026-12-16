// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerCurrencyByCurrencyNo returns every emea broker currency matching the currency no.
func (s *Store) FindEmeaBrokerCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaBrokerCurrency, error) {
	const q = `SELECT currency_no, broker_ref, effective_date, settlement_date, rate_pct, deductible_amount
		FROM qnm.emea_broker_currency WHERE currency_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCurrency
	for rows.Next() {
		var r EmeaBrokerCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.BrokerRef, &r.EffectiveDate, &r.SettlementDate, &r.RatePct, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCurrencyByExpiryDate returns every emea broker currency matching the expiry date.
func (s *Store) FindEmeaBrokerCurrencyByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaBrokerCurrency, error) {
	const q = `SELECT currency_no, broker_ref, effective_date, settlement_date, rate_pct, deductible_amount
		FROM qnm.emea_broker_currency WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCurrencyByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCurrency
	for rows.Next() {
		var r EmeaBrokerCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.BrokerRef, &r.EffectiveDate, &r.SettlementDate, &r.RatePct, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerCurrencyWithinLimit2 reconciles emea broker currency for the monthly bordereau.
func IsEmeaBrokerCurrencyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCurrencyWithinTolerance2 re-rates emea broker currency for the claims handler queue.
func IsEmeaBrokerCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCurrencyWithinAppetite2 reconciles emea broker currency before it reaches the ledger.
func IsEmeaBrokerCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerCurrencyWithinAuthority2 recalculates emea broker currency ahead of the audit cut-off.
func IsEmeaBrokerCurrencyWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerCurrencyWithinAppetite3 reconciles emea broker currency before it reaches the ledger.
func IsEmeaBrokerCurrencyWithinAppetite3(amount float64, ceiling float64) bool {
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

