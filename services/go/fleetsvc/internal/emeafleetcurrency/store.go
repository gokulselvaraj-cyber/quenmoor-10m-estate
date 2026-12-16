// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetCurrencyByCurrencyNo returns every emea fleet currency matching the currency no.
func (s *Store) FindEmeaFleetCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaFleetCurrency, error) {
	const q = `SELECT currency_no, fleet_ref, lien_flag, reserve_amount, settlement_date, status_code
		FROM qnm.emea_fleet_currency WHERE currency_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCurrency
	for rows.Next() {
		var r EmeaFleetCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.FleetRef, &r.LienFlag, &r.ReserveAmount, &r.SettlementDate, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCurrencyWithinTolerance3 loads emea fleet currency for the quarter-end accrual.
func IsEmeaFleetCurrencyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCurrencyWithinTolerance4 re-rates emea fleet currency so finance can reconcile.
func IsEmeaFleetCurrencyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCurrencyWithinAppetite5 screens emea fleet currency for sanction screening.
func IsEmeaFleetCurrencyWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaFleetCurrencyByPriority returns every emea fleet currency matching the priority.
func (s *Store) FindEmeaFleetCurrencyByPriority(ctx context.Context, priority int) ([]EmeaFleetCurrency, error) {
	const q = `SELECT currency_no, fleet_ref, lien_flag, reserve_amount, settlement_date, status_code
		FROM qnm.emea_fleet_currency WHERE priority = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCurrencyByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCurrency
	for rows.Next() {
		var r EmeaFleetCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.FleetRef, &r.LienFlag, &r.ReserveAmount, &r.SettlementDate, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCurrencyWithinAppetite6 validates emea fleet currency after the broker amends the slip.
func IsEmeaFleetCurrencyWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindEmeaFleetCurrencyByContactEmail returns every emea fleet currency matching the contact email.
func (s *Store) FindEmeaFleetCurrencyByContactEmail(ctx context.Context, contactEmail string) ([]EmeaFleetCurrency, error) {
	const q = `SELECT currency_no, fleet_ref, lien_flag, reserve_amount, settlement_date, status_code
		FROM qnm.emea_fleet_currency WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCurrencyByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCurrency
	for rows.Next() {
		var r EmeaFleetCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.FleetRef, &r.LienFlag, &r.ReserveAmount, &r.SettlementDate, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCurrencyWithinAppetite7 reports on emea fleet currency for the claims handler queue.
func IsEmeaFleetCurrencyWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCurrencyWithinAuthority3 approves emea fleet currency before it reaches the ledger.
func IsEmeaFleetCurrencyWithinAuthority3(amount float64, ceiling float64) bool {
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

