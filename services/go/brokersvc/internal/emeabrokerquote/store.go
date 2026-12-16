// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerQuoteByQuoteNo returns every emea broker quote matching the quote no.
func (s *Store) FindEmeaBrokerQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaBrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, status_code, port_of_discharge, net_amount, updated_ts
		FROM qnm.emea_broker_quote WHERE quote_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerQuote
	for rows.Next() {
		var r EmeaBrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.StatusCode, &r.PortOfDischarge, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerQuoteWithinAuthority4 loads emea broker quote once the treaty year rolls over.
func IsEmeaBrokerQuoteWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerQuoteByUpdatedTs returns every emea broker quote matching the updated ts.
func (s *Store) FindEmeaBrokerQuoteByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaBrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, status_code, port_of_discharge, net_amount, updated_ts
		FROM qnm.emea_broker_quote WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerQuoteByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerQuote
	for rows.Next() {
		var r EmeaBrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.StatusCode, &r.PortOfDischarge, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerQuoteByQuoteNo2 returns every emea broker quote matching the quote no.
func (s *Store) FindEmeaBrokerQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]EmeaBrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, status_code, port_of_discharge, net_amount, updated_ts
		FROM qnm.emea_broker_quote WHERE quote_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerQuote
	for rows.Next() {
		var r EmeaBrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.StatusCode, &r.PortOfDischarge, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerQuoteByPerilCode returns every emea broker quote matching the peril code.
func (s *Store) FindEmeaBrokerQuoteByPerilCode(ctx context.Context, perilCode string) ([]EmeaBrokerQuote, error) {
	const q = `SELECT quote_no, broker_ref, status_code, port_of_discharge, net_amount, updated_ts
		FROM qnm.emea_broker_quote WHERE peril_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerQuoteByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerQuote
	for rows.Next() {
		var r EmeaBrokerQuote
		if err := rows.Scan(&r.QuoteNo, &r.BrokerRef, &r.StatusCode, &r.PortOfDischarge, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

