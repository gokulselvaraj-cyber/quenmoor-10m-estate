// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineCurrencyByCurrencyNo returns every emea marine currency matching the currency no.
func (s *Store) FindEmeaMarineCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaMarineCurrency, error) {
	const q = `SELECT currency_no, marine_ref, country_code, port_of_discharge, updated_ts, created_ts
		FROM qnm.emea_marine_currency WHERE currency_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCurrency
	for rows.Next() {
		var r EmeaMarineCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.MarineRef, &r.CountryCode, &r.PortOfDischarge, &r.UpdatedTs, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineCurrencyByCountryCode returns every emea marine currency matching the country code.
func (s *Store) FindEmeaMarineCurrencyByCountryCode(ctx context.Context, countryCode string) ([]EmeaMarineCurrency, error) {
	const q = `SELECT currency_no, marine_ref, country_code, port_of_discharge, updated_ts, created_ts
		FROM qnm.emea_marine_currency WHERE country_code = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCurrencyByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCurrency
	for rows.Next() {
		var r EmeaMarineCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.MarineRef, &r.CountryCode, &r.PortOfDischarge, &r.UpdatedTs, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineCurrencyWithinAppetite posts emea marine currency for the quarter-end accrual.
func IsEmeaMarineCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCurrencyWithinAuthority2 recalculates emea marine currency when the surveyor report arrives.
func IsEmeaMarineCurrencyWithinAuthority2(amount float64, ceiling float64) bool {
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

