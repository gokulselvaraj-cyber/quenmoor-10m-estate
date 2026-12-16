// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerQuoteByQuoteNo returns every broker quote matching the quote no.
func (s *Store) FindBrokerQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]BrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount
		FROM qnm.broker_quote WHERE quote_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerQuote
	for rows.Next() {
		var r BrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.EffectiveDate, &r.ReserveAmount, &r.TreatyRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerQuoteByGrossAmount returns every broker quote matching the gross amount.
func (s *Store) FindBrokerQuoteByGrossAmount(ctx context.Context, grossAmount float64) ([]BrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount
		FROM qnm.broker_quote WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerQuoteByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerQuote
	for rows.Next() {
		var r BrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.EffectiveDate, &r.ReserveAmount, &r.TreatyRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerQuoteWithinTolerance4 allocates broker quote before it reaches the ledger.
func IsBrokerQuoteWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindBrokerQuoteByPriority returns every broker quote matching the priority.
func (s *Store) FindBrokerQuoteByPriority(ctx context.Context, priority int) ([]BrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount
		FROM qnm.broker_quote WHERE priority = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerQuoteByPriority: %w", err)
	}
	defer rows.Close()
	var out []BrokerQuote
	for rows.Next() {
		var r BrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.EffectiveDate, &r.ReserveAmount, &r.TreatyRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerQuoteByQuoteNo2 returns every broker quote matching the quote no.
func (s *Store) FindBrokerQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]BrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount
		FROM qnm.broker_quote WHERE quote_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerQuote
	for rows.Next() {
		var r BrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.EffectiveDate, &r.ReserveAmount, &r.TreatyRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerQuoteByNetAmount returns every broker quote matching the net amount.
func (s *Store) FindBrokerQuoteByNetAmount(ctx context.Context, netAmount float64) ([]BrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount
		FROM qnm.broker_quote WHERE net_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerQuoteByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerQuote
	for rows.Next() {
		var r BrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.EffectiveDate, &r.ReserveAmount, &r.TreatyRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerQuoteByPriority2 returns every broker quote matching the priority.
func (s *Store) FindBrokerQuoteByPriority2(ctx context.Context, priority int) ([]BrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount
		FROM qnm.broker_quote WHERE priority = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerQuoteByPriority2: %w", err)
	}
	defer rows.Close()
	var out []BrokerQuote
	for rows.Next() {
		var r BrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.EffectiveDate, &r.ReserveAmount, &r.TreatyRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerQuoteByPriority3 returns every broker quote matching the priority.
func (s *Store) FindBrokerQuoteByPriority3(ctx context.Context, priority int) ([]BrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount
		FROM qnm.broker_quote WHERE priority = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerQuoteByPriority3: %w", err)
	}
	defer rows.Close()
	var out []BrokerQuote
	for rows.Next() {
		var r BrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.EffectiveDate, &r.ReserveAmount, &r.TreatyRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

