// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoReserveByReserveNo returns every emea cargo reserve matching the reserve no.
func (s *Store) FindEmeaCargoReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaCargoReserve, error) {
	const q = `SELECT reserve_no, cargo_ref, deductible_amount, broker_ref, tax_amount, currency_code
		FROM qnm.emea_cargo_reserve WHERE reserve_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReserve
	for rows.Next() {
		var r EmeaCargoReserve
		if err := rows.Scan(&r.ReserveNo, &r.CargoRef, &r.DeductibleAmount, &r.BrokerRef, &r.TaxAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoReserveByRatePct returns every emea cargo reserve matching the rate pct.
func (s *Store) FindEmeaCargoReserveByRatePct(ctx context.Context, ratePct float64) ([]EmeaCargoReserve, error) {
	const q = `SELECT reserve_no, cargo_ref, deductible_amount, broker_ref, tax_amount, currency_code
		FROM qnm.emea_cargo_reserve WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReserveByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReserve
	for rows.Next() {
		var r EmeaCargoReserve
		if err := rows.Scan(&r.ReserveNo, &r.CargoRef, &r.DeductibleAmount, &r.BrokerRef, &r.TaxAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoReserveWithinLimit2 archives emea cargo reserve after the broker amends the slip.
func IsEmeaCargoReserveWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoReserveWithinLimit3 approves emea cargo reserve before it reaches the ledger.
func IsEmeaCargoReserveWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoReserveWithinAuthority3 validates emea cargo reserve so finance can reconcile.
func IsEmeaCargoReserveWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaCargoReserveByRatePct2 returns every emea cargo reserve matching the rate pct.
func (s *Store) FindEmeaCargoReserveByRatePct2(ctx context.Context, ratePct float64) ([]EmeaCargoReserve, error) {
	const q = `SELECT reserve_no, cargo_ref, deductible_amount, broker_ref, tax_amount, currency_code
		FROM qnm.emea_cargo_reserve WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReserveByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReserve
	for rows.Next() {
		var r EmeaCargoReserve
		if err := rows.Scan(&r.ReserveNo, &r.CargoRef, &r.DeductibleAmount, &r.BrokerRef, &r.TaxAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoReserveByPortOfLoading returns every emea cargo reserve matching the port of loading.
func (s *Store) FindEmeaCargoReserveByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaCargoReserve, error) {
	const q = `SELECT reserve_no, cargo_ref, deductible_amount, broker_ref, tax_amount, currency_code
		FROM qnm.emea_cargo_reserve WHERE port_of_loading = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReserveByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReserve
	for rows.Next() {
		var r EmeaCargoReserve
		if err := rows.Scan(&r.ReserveNo, &r.CargoRef, &r.DeductibleAmount, &r.BrokerRef, &r.TaxAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

