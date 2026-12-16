// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinequote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineQuoteByQuoteNo returns every emea marine quote matching the quote no.
func (s *Store) FindEmeaMarineQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaMarineQuote, error) {
	const q = `SELECT quote_no, marine_ref, gross_amount, insured_name, priority, port_of_loading
		FROM qnm.emea_marine_quote WHERE quote_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineQuote
	for rows.Next() {
		var r EmeaMarineQuote
		if err := rows.Scan(&r.QuoteNo, &r.MarineRef, &r.GrossAmount, &r.InsuredName, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineQuoteByTaxAmount returns every emea marine quote matching the tax amount.
func (s *Store) FindEmeaMarineQuoteByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaMarineQuote, error) {
	const q = `SELECT quote_no, marine_ref, gross_amount, insured_name, priority, port_of_loading
		FROM qnm.emea_marine_quote WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineQuoteByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineQuote
	for rows.Next() {
		var r EmeaMarineQuote
		if err := rows.Scan(&r.QuoteNo, &r.MarineRef, &r.GrossAmount, &r.InsuredName, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineQuoteByQuantity returns every emea marine quote matching the quantity.
func (s *Store) FindEmeaMarineQuoteByQuantity(ctx context.Context, quantity int) ([]EmeaMarineQuote, error) {
	const q = `SELECT quote_no, marine_ref, gross_amount, insured_name, priority, port_of_loading
		FROM qnm.emea_marine_quote WHERE quantity = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineQuoteByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineQuote
	for rows.Next() {
		var r EmeaMarineQuote
		if err := rows.Scan(&r.QuoteNo, &r.MarineRef, &r.GrossAmount, &r.InsuredName, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineQuoteWithinAppetite2 allocates emea marine quote once the treaty year rolls over.
func IsEmeaMarineQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

