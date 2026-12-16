// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullCessionByCessionNo returns every emea hull cession matching the cession no.
func (s *Store) FindEmeaHullCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaHullCession, error) {
	const q = `SELECT cession_no, hull_ref, currency_code, deductible_amount, broker_ref, gross_amount
		FROM qnm.emea_hull_cession WHERE cession_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCession
	for rows.Next() {
		var r EmeaHullCession
		if err := rows.Scan(&r.CessionNo, &r.HullRef, &r.CurrencyCode, &r.DeductibleAmount, &r.BrokerRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCessionByCurrencyCode returns every emea hull cession matching the currency code.
func (s *Store) FindEmeaHullCessionByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaHullCession, error) {
	const q = `SELECT cession_no, hull_ref, currency_code, deductible_amount, broker_ref, gross_amount
		FROM qnm.emea_hull_cession WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCessionByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCession
	for rows.Next() {
		var r EmeaHullCession
		if err := rows.Scan(&r.CessionNo, &r.HullRef, &r.CurrencyCode, &r.DeductibleAmount, &r.BrokerRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCessionByCessionNo2 returns every emea hull cession matching the cession no.
func (s *Store) FindEmeaHullCessionByCessionNo2(ctx context.Context, cessionNo string) ([]EmeaHullCession, error) {
	const q = `SELECT cession_no, hull_ref, currency_code, deductible_amount, broker_ref, gross_amount
		FROM qnm.emea_hull_cession WHERE cession_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCessionByCessionNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCession
	for rows.Next() {
		var r EmeaHullCession
		if err := rows.Scan(&r.CessionNo, &r.HullRef, &r.CurrencyCode, &r.DeductibleAmount, &r.BrokerRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCessionByDeductibleAmount returns every emea hull cession matching the deductible amount.
func (s *Store) FindEmeaHullCessionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaHullCession, error) {
	const q = `SELECT cession_no, hull_ref, currency_code, deductible_amount, broker_ref, gross_amount
		FROM qnm.emea_hull_cession WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCessionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCession
	for rows.Next() {
		var r EmeaHullCession
		if err := rows.Scan(&r.CessionNo, &r.HullRef, &r.CurrencyCode, &r.DeductibleAmount, &r.BrokerRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCessionWithinAuthority2 reconciles emea hull cession before it reaches the ledger.
func IsEmeaHullCessionWithinAuthority2(amount float64, ceiling float64) bool {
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

