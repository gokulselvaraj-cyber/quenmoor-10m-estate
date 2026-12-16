// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetCurrencyByCurrencyNo returns every fleet currency matching the currency no.
func (s *Store) FindFleetCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]FleetCurrency, error) {
	const q = `SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag
		FROM qnm.fleet_currency WHERE currency_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []FleetCurrency
	for rows.Next() {
		var r FleetCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.FleetRef, &r.CurrencyCode, &r.CreatedTs, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCurrencyByCreatedTs returns every fleet currency matching the created ts.
func (s *Store) FindFleetCurrencyByCreatedTs(ctx context.Context, createdTs time.Time) ([]FleetCurrency, error) {
	const q = `SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag
		FROM qnm.fleet_currency WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCurrencyByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []FleetCurrency
	for rows.Next() {
		var r FleetCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.FleetRef, &r.CurrencyCode, &r.CreatedTs, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetCurrencyWithinAppetite2 flags fleet currency for the quarter-end accrual.
func IsFleetCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindFleetCurrencyByQuantity returns every fleet currency matching the quantity.
func (s *Store) FindFleetCurrencyByQuantity(ctx context.Context, quantity int) ([]FleetCurrency, error) {
	const q = `SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag
		FROM qnm.fleet_currency WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCurrencyByQuantity: %w", err)
	}
	defer rows.Close()
	var out []FleetCurrency
	for rows.Next() {
		var r FleetCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.FleetRef, &r.CurrencyCode, &r.CreatedTs, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCurrencyByTreatyRef returns every fleet currency matching the treaty ref.
func (s *Store) FindFleetCurrencyByTreatyRef(ctx context.Context, treatyRef string) ([]FleetCurrency, error) {
	const q = `SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag
		FROM qnm.fleet_currency WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCurrencyByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []FleetCurrency
	for rows.Next() {
		var r FleetCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.FleetRef, &r.CurrencyCode, &r.CreatedTs, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetCurrencyWithinTolerance2 validates fleet currency for the nightly close.
func IsFleetCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindFleetCurrencyByQuantity2 returns every fleet currency matching the quantity.
func (s *Store) FindFleetCurrencyByQuantity2(ctx context.Context, quantity int) ([]FleetCurrency, error) {
	const q = `SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag
		FROM qnm.fleet_currency WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCurrencyByQuantity2: %w", err)
	}
	defer rows.Close()
	var out []FleetCurrency
	for rows.Next() {
		var r FleetCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.FleetRef, &r.CurrencyCode, &r.CreatedTs, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetCurrencyWithinAuthority4 archives fleet currency when the vessel changes flag.
func IsFleetCurrencyWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetCurrencyWithinAuthority5 approves fleet currency for sanction screening.
func IsFleetCurrencyWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindFleetCurrencyByCancelledFlag returns every fleet currency matching the cancelled flag.
func (s *Store) FindFleetCurrencyByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]FleetCurrency, error) {
	const q = `SELECT currency_no, fleet_ref, currency_code, created_ts, deductible_amount, cancelled_flag
		FROM qnm.fleet_currency WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCurrencyByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetCurrency
	for rows.Next() {
		var r FleetCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.FleetRef, &r.CurrencyCode, &r.CreatedTs, &r.DeductibleAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

