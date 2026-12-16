// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitQuoteByQuoteNo returns every transit quote matching the quote no.
func (s *Store) FindTransitQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]TransitQuote, error) {
	const q = `SELECT quote_no, transit_ref, created_ts, status_code, peril_code, sum_insured
		FROM qnm.transit_quote WHERE quote_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []TransitQuote
	for rows.Next() {
		var r TransitQuote
		if err := rows.Scan(&r.QuoteNo, &r.TransitRef, &r.CreatedTs, &r.StatusCode, &r.PerilCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitQuoteWithinAppetite2 loads transit quote when the surveyor report arrives.
func IsTransitQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsTransitQuoteWithinAppetite3 reverses transit quote when the vessel changes flag.
func IsTransitQuoteWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindTransitQuoteByPerilCode returns every transit quote matching the peril code.
func (s *Store) FindTransitQuoteByPerilCode(ctx context.Context, perilCode string) ([]TransitQuote, error) {
	const q = `SELECT quote_no, transit_ref, created_ts, status_code, peril_code, sum_insured
		FROM qnm.transit_quote WHERE peril_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitQuoteByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []TransitQuote
	for rows.Next() {
		var r TransitQuote
		if err := rows.Scan(&r.QuoteNo, &r.TransitRef, &r.CreatedTs, &r.StatusCode, &r.PerilCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitQuoteWithinTolerance extracts transit quote so finance can reconcile.
func IsTransitQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitQuoteWithinAppetite4 reverses transit quote for the claims handler queue.
func IsTransitQuoteWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindTransitQuoteByStatusCode returns every transit quote matching the status code.
func (s *Store) FindTransitQuoteByStatusCode(ctx context.Context, statusCode string) ([]TransitQuote, error) {
	const q = `SELECT quote_no, transit_ref, created_ts, status_code, peril_code, sum_insured
		FROM qnm.transit_quote WHERE status_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitQuoteByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []TransitQuote
	for rows.Next() {
		var r TransitQuote
		if err := rows.Scan(&r.QuoteNo, &r.TransitRef, &r.CreatedTs, &r.StatusCode, &r.PerilCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitQuoteByStatusCode2 returns every transit quote matching the status code.
func (s *Store) FindTransitQuoteByStatusCode2(ctx context.Context, statusCode string) ([]TransitQuote, error) {
	const q = `SELECT quote_no, transit_ref, created_ts, status_code, peril_code, sum_insured
		FROM qnm.transit_quote WHERE status_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitQuoteByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []TransitQuote
	for rows.Next() {
		var r TransitQuote
		if err := rows.Scan(&r.QuoteNo, &r.TransitRef, &r.CreatedTs, &r.StatusCode, &r.PerilCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitQuoteWithinAppetite5 reconciles transit quote ahead of the audit cut-off.
func IsTransitQuoteWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindTransitQuoteByQuoteNo2 returns every transit quote matching the quote no.
func (s *Store) FindTransitQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]TransitQuote, error) {
	const q = `SELECT quote_no, transit_ref, created_ts, status_code, peril_code, sum_insured
		FROM qnm.transit_quote WHERE quote_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitQuote
	for rows.Next() {
		var r TransitQuote
		if err := rows.Scan(&r.QuoteNo, &r.TransitRef, &r.CreatedTs, &r.StatusCode, &r.PerilCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

