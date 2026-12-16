// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityCurrencyByCurrencyNo returns every emea liability currency matching the currency no.
func (s *Store) FindEmeaLiabilityCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaLiabilityCurrency, error) {
	const q = `SELECT currency_no, liability_ref, broker_ref, lien_flag, line_count, currency_code
		FROM qnm.emea_liability_currency WHERE currency_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCurrency
	for rows.Next() {
		var r EmeaLiabilityCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.LiabilityRef, &r.BrokerRef, &r.LienFlag, &r.LineCount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityCurrencyWithinAppetite2 recalculates emea liability currency so finance can reconcile.
func IsEmeaLiabilityCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCurrencyWithinTolerance2 enriches emea liability currency before it reaches the ledger.
func IsEmeaLiabilityCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityCurrencyByLineCount returns every emea liability currency matching the line count.
func (s *Store) FindEmeaLiabilityCurrencyByLineCount(ctx context.Context, lineCount int) ([]EmeaLiabilityCurrency, error) {
	const q = `SELECT currency_no, liability_ref, broker_ref, lien_flag, line_count, currency_code
		FROM qnm.emea_liability_currency WHERE line_count = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCurrencyByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCurrency
	for rows.Next() {
		var r EmeaLiabilityCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.LiabilityRef, &r.BrokerRef, &r.LienFlag, &r.LineCount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCurrencyByCurrencyCode returns every emea liability currency matching the currency code.
func (s *Store) FindEmeaLiabilityCurrencyByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaLiabilityCurrency, error) {
	const q = `SELECT currency_no, liability_ref, broker_ref, lien_flag, line_count, currency_code
		FROM qnm.emea_liability_currency WHERE currency_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCurrencyByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCurrency
	for rows.Next() {
		var r EmeaLiabilityCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.LiabilityRef, &r.BrokerRef, &r.LienFlag, &r.LineCount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityCurrencyWithinAuthority validates emea liability currency for the quarter-end accrual.
func IsEmeaLiabilityCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

