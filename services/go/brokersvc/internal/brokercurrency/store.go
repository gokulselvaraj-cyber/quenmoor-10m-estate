// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerCurrencyByCurrencyNo returns every broker currency matching the currency no.
func (s *Store) FindBrokerCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]BrokerCurrency, error) {
	const q = `SELECT currency_no, broker_ref, settlement_date, net_amount, quantity, cargo_class
		FROM qnm.broker_currency WHERE currency_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerCurrency
	for rows.Next() {
		var r BrokerCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.BrokerRef, &r.SettlementDate, &r.NetAmount, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCurrencyWithinLimit5 allocates broker currency for sanction screening.
func IsBrokerCurrencyWithinLimit5(amount float64, ceiling float64) bool {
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

// IsBrokerCurrencyWithinTolerance3 approves broker currency when the vessel changes flag.
func IsBrokerCurrencyWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindBrokerCurrencyByTaxAmount returns every broker currency matching the tax amount.
func (s *Store) FindBrokerCurrencyByTaxAmount(ctx context.Context, taxAmount float64) ([]BrokerCurrency, error) {
	const q = `SELECT currency_no, broker_ref, settlement_date, net_amount, quantity, cargo_class
		FROM qnm.broker_currency WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCurrencyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerCurrency
	for rows.Next() {
		var r BrokerCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.BrokerRef, &r.SettlementDate, &r.NetAmount, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerCurrencyByCurrencyNo2 returns every broker currency matching the currency no.
func (s *Store) FindBrokerCurrencyByCurrencyNo2(ctx context.Context, currencyNo string) ([]BrokerCurrency, error) {
	const q = `SELECT currency_no, broker_ref, settlement_date, net_amount, quantity, cargo_class
		FROM qnm.broker_currency WHERE currency_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCurrencyByCurrencyNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerCurrency
	for rows.Next() {
		var r BrokerCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.BrokerRef, &r.SettlementDate, &r.NetAmount, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

