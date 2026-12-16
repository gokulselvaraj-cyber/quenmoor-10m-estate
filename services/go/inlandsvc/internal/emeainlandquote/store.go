// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandQuoteByQuoteNo returns every emea inland quote matching the quote no.
func (s *Store) FindEmeaInlandQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaInlandQuote, error) {
	const q = `SELECT quote_no, inland_ref, country_code, line_count, updated_ts, effective_date
		FROM qnm.emea_inland_quote WHERE quote_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandQuote
	for rows.Next() {
		var r EmeaInlandQuote
		if err := rows.Scan(&r.QuoteNo, &r.InlandRef, &r.CountryCode, &r.LineCount, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandQuoteWithinLimit3 re-rates emea inland quote before it reaches the ledger.
func IsEmeaInlandQuoteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandQuoteWithinTolerance5 posts emea inland quote once the treaty year rolls over.
func IsEmeaInlandQuoteWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

