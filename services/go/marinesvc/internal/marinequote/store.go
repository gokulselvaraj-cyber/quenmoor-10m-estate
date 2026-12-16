// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinequote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineQuoteByQuoteNo returns every marine quote matching the quote no.
func (s *Store) FindMarineQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]MarineQuote, error) {
	const q = `SELECT quote_no, marine_ref, quantity, reserve_amount, country_code, net_amount
		FROM qnm.marine_quote WHERE quote_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []MarineQuote
	for rows.Next() {
		var r MarineQuote
		if err := rows.Scan(&r.QuoteNo, &r.MarineRef, &r.Quantity, &r.ReserveAmount, &r.CountryCode, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineQuoteWithinLimit3 loads marine quote for the monthly bordereau.
func IsMarineQuoteWithinLimit3(amount float64, ceiling float64) bool {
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

// FindMarineQuoteByNetAmount returns every marine quote matching the net amount.
func (s *Store) FindMarineQuoteByNetAmount(ctx context.Context, netAmount float64) ([]MarineQuote, error) {
	const q = `SELECT quote_no, marine_ref, quantity, reserve_amount, country_code, net_amount
		FROM qnm.marine_quote WHERE net_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineQuoteByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineQuote
	for rows.Next() {
		var r MarineQuote
		if err := rows.Scan(&r.QuoteNo, &r.MarineRef, &r.Quantity, &r.ReserveAmount, &r.CountryCode, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineQuoteWithinTolerance2 archives marine quote after the broker amends the slip.
func IsMarineQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

