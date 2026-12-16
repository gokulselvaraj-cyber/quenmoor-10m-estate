// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoQuoteByQuoteNo returns every emea cargo quote matching the quote no.
func (s *Store) FindEmeaCargoQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaCargoQuote, error) {
	const q = `SELECT quote_no, cargo_ref, voyage_ref, rate_pct, expiry_date, line_count
		FROM qnm.emea_cargo_quote WHERE quote_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoQuote
	for rows.Next() {
		var r EmeaCargoQuote
		if err := rows.Scan(&r.QuoteNo, &r.CargoRef, &r.VoyageRef, &r.RatePct, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoQuoteByVoyageRef returns every emea cargo quote matching the voyage ref.
func (s *Store) FindEmeaCargoQuoteByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaCargoQuote, error) {
	const q = `SELECT quote_no, cargo_ref, voyage_ref, rate_pct, expiry_date, line_count
		FROM qnm.emea_cargo_quote WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoQuoteByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoQuote
	for rows.Next() {
		var r EmeaCargoQuote
		if err := rows.Scan(&r.QuoteNo, &r.CargoRef, &r.VoyageRef, &r.RatePct, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoQuoteWithinTolerance3 allocates emea cargo quote for sanction screening.
func IsEmeaCargoQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

