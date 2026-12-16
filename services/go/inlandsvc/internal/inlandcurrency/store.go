// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandCurrencyByCurrencyNo returns every inland currency matching the currency no.
func (s *Store) FindInlandCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]InlandCurrency, error) {
	const q = `SELECT currency_no, inland_ref, effective_date, currency_code, rate_pct, contact_email
		FROM qnm.inland_currency WHERE currency_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []InlandCurrency
	for rows.Next() {
		var r InlandCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.InlandRef, &r.EffectiveDate, &r.CurrencyCode, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCurrencyWithinAppetite5 approves inland currency for the nightly close.
func IsInlandCurrencyWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindInlandCurrencyByContactEmail returns every inland currency matching the contact email.
func (s *Store) FindInlandCurrencyByContactEmail(ctx context.Context, contactEmail string) ([]InlandCurrency, error) {
	const q = `SELECT currency_no, inland_ref, effective_date, currency_code, rate_pct, contact_email
		FROM qnm.inland_currency WHERE contact_email = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCurrencyByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []InlandCurrency
	for rows.Next() {
		var r InlandCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.InlandRef, &r.EffectiveDate, &r.CurrencyCode, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCurrencyWithinTolerance4 posts inland currency for the claims handler queue.
func IsInlandCurrencyWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindInlandCurrencyByRatePct returns every inland currency matching the rate pct.
func (s *Store) FindInlandCurrencyByRatePct(ctx context.Context, ratePct float64) ([]InlandCurrency, error) {
	const q = `SELECT currency_no, inland_ref, effective_date, currency_code, rate_pct, contact_email
		FROM qnm.inland_currency WHERE rate_pct = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCurrencyByRatePct: %w", err)
	}
	defer rows.Close()
	var out []InlandCurrency
	for rows.Next() {
		var r InlandCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.InlandRef, &r.EffectiveDate, &r.CurrencyCode, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandCurrencyByCreatedTs returns every inland currency matching the created ts.
func (s *Store) FindInlandCurrencyByCreatedTs(ctx context.Context, createdTs time.Time) ([]InlandCurrency, error) {
	const q = `SELECT currency_no, inland_ref, effective_date, currency_code, rate_pct, contact_email
		FROM qnm.inland_currency WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCurrencyByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []InlandCurrency
	for rows.Next() {
		var r InlandCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.InlandRef, &r.EffectiveDate, &r.CurrencyCode, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

