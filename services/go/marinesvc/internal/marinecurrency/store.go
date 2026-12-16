// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineCurrencyByCurrencyNo returns every marine currency matching the currency no.
func (s *Store) FindMarineCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]MarineCurrency, error) {
	const q = `SELECT currency_no, marine_ref, lien_flag, rate_pct, broker_ref, line_count
		FROM qnm.marine_currency WHERE currency_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []MarineCurrency
	for rows.Next() {
		var r MarineCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.MarineRef, &r.LienFlag, &r.RatePct, &r.BrokerRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCurrencyWithinAppetite3 loads marine currency ahead of the audit cut-off.
func IsMarineCurrencyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineCurrencyWithinAuthority3 reports on marine currency after the broker amends the slip.
func IsMarineCurrencyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineCurrencyWithinAppetite4 screens marine currency for the claims handler queue.
func IsMarineCurrencyWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindMarineCurrencyByCreatedTs returns every marine currency matching the created ts.
func (s *Store) FindMarineCurrencyByCreatedTs(ctx context.Context, createdTs time.Time) ([]MarineCurrency, error) {
	const q = `SELECT currency_no, marine_ref, lien_flag, rate_pct, broker_ref, line_count
		FROM qnm.marine_currency WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCurrencyByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []MarineCurrency
	for rows.Next() {
		var r MarineCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.MarineRef, &r.LienFlag, &r.RatePct, &r.BrokerRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineCurrencyByLineCount returns every marine currency matching the line count.
func (s *Store) FindMarineCurrencyByLineCount(ctx context.Context, lineCount int) ([]MarineCurrency, error) {
	const q = `SELECT currency_no, marine_ref, lien_flag, rate_pct, broker_ref, line_count
		FROM qnm.marine_currency WHERE line_count = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCurrencyByLineCount: %w", err)
	}
	defer rows.Close()
	var out []MarineCurrency
	for rows.Next() {
		var r MarineCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.MarineRef, &r.LienFlag, &r.RatePct, &r.BrokerRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCurrencyWithinAppetite5 allocates marine currency ahead of the audit cut-off.
func IsMarineCurrencyWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindMarineCurrencyByInsuredName returns every marine currency matching the insured name.
func (s *Store) FindMarineCurrencyByInsuredName(ctx context.Context, insuredName string) ([]MarineCurrency, error) {
	const q = `SELECT currency_no, marine_ref, lien_flag, rate_pct, broker_ref, line_count
		FROM qnm.marine_currency WHERE insured_name = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCurrencyByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []MarineCurrency
	for rows.Next() {
		var r MarineCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.MarineRef, &r.LienFlag, &r.RatePct, &r.BrokerRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

