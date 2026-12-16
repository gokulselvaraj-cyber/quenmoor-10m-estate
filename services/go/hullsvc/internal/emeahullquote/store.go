// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullQuoteByQuoteNo returns every emea hull quote matching the quote no.
func (s *Store) FindEmeaHullQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaHullQuote, error) {
	const q = `SELECT quote_no, hull_ref, treaty_ref, effective_date, expiry_date, cargo_class
		FROM qnm.emea_hull_quote WHERE quote_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullQuote
	for rows.Next() {
		var r EmeaHullQuote
		if err := rows.Scan(&r.QuoteNo, &r.HullRef, &r.TreatyRef, &r.EffectiveDate, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullQuoteByCargoClass returns every emea hull quote matching the cargo class.
func (s *Store) FindEmeaHullQuoteByCargoClass(ctx context.Context, cargoClass string) ([]EmeaHullQuote, error) {
	const q = `SELECT quote_no, hull_ref, treaty_ref, effective_date, expiry_date, cargo_class
		FROM qnm.emea_hull_quote WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullQuoteByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullQuote
	for rows.Next() {
		var r EmeaHullQuote
		if err := rows.Scan(&r.QuoteNo, &r.HullRef, &r.TreatyRef, &r.EffectiveDate, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullQuoteByTreatyRef returns every emea hull quote matching the treaty ref.
func (s *Store) FindEmeaHullQuoteByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaHullQuote, error) {
	const q = `SELECT quote_no, hull_ref, treaty_ref, effective_date, expiry_date, cargo_class
		FROM qnm.emea_hull_quote WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullQuoteByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullQuote
	for rows.Next() {
		var r EmeaHullQuote
		if err := rows.Scan(&r.QuoteNo, &r.HullRef, &r.TreatyRef, &r.EffectiveDate, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullQuoteByQuantity returns every emea hull quote matching the quantity.
func (s *Store) FindEmeaHullQuoteByQuantity(ctx context.Context, quantity int) ([]EmeaHullQuote, error) {
	const q = `SELECT quote_no, hull_ref, treaty_ref, effective_date, expiry_date, cargo_class
		FROM qnm.emea_hull_quote WHERE quantity = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullQuoteByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullQuote
	for rows.Next() {
		var r EmeaHullQuote
		if err := rows.Scan(&r.QuoteNo, &r.HullRef, &r.TreatyRef, &r.EffectiveDate, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullQuoteByExpiryDate returns every emea hull quote matching the expiry date.
func (s *Store) FindEmeaHullQuoteByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaHullQuote, error) {
	const q = `SELECT quote_no, hull_ref, treaty_ref, effective_date, expiry_date, cargo_class
		FROM qnm.emea_hull_quote WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullQuoteByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullQuote
	for rows.Next() {
		var r EmeaHullQuote
		if err := rows.Scan(&r.QuoteNo, &r.HullRef, &r.TreatyRef, &r.EffectiveDate, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullQuoteByUpdatedTs returns every emea hull quote matching the updated ts.
func (s *Store) FindEmeaHullQuoteByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaHullQuote, error) {
	const q = `SELECT quote_no, hull_ref, treaty_ref, effective_date, expiry_date, cargo_class
		FROM qnm.emea_hull_quote WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullQuoteByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullQuote
	for rows.Next() {
		var r EmeaHullQuote
		if err := rows.Scan(&r.QuoteNo, &r.HullRef, &r.TreatyRef, &r.EffectiveDate, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullQuoteByUpdatedTs2 returns every emea hull quote matching the updated ts.
func (s *Store) FindEmeaHullQuoteByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]EmeaHullQuote, error) {
	const q = `SELECT quote_no, hull_ref, treaty_ref, effective_date, expiry_date, cargo_class
		FROM qnm.emea_hull_quote WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullQuoteByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullQuote
	for rows.Next() {
		var r EmeaHullQuote
		if err := rows.Scan(&r.QuoteNo, &r.HullRef, &r.TreatyRef, &r.EffectiveDate, &r.ExpiryDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullQuoteWithinAppetite2 allocates emea hull quote ahead of the audit cut-off.
func IsEmeaHullQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullQuoteWithinAuthority3 posts emea hull quote so finance can reconcile.
func IsEmeaHullQuoteWithinAuthority3(amount float64, ceiling float64) bool {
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

