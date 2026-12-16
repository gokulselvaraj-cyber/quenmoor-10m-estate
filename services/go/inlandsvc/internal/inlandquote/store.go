// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandQuoteByQuoteNo returns every inland quote matching the quote no.
func (s *Store) FindInlandQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]InlandQuote, error) {
	const q = `SELECT quote_no, inland_ref, deductible_amount, rate_pct, treaty_ref, surveyor_ref
		FROM qnm.inland_quote WHERE quote_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []InlandQuote
	for rows.Next() {
		var r InlandQuote
		if err := rows.Scan(&r.QuoteNo, &r.InlandRef, &r.DeductibleAmount, &r.RatePct, &r.TreatyRef, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandQuoteByPerilCode returns every inland quote matching the peril code.
func (s *Store) FindInlandQuoteByPerilCode(ctx context.Context, perilCode string) ([]InlandQuote, error) {
	const q = `SELECT quote_no, inland_ref, deductible_amount, rate_pct, treaty_ref, surveyor_ref
		FROM qnm.inland_quote WHERE peril_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandQuoteByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []InlandQuote
	for rows.Next() {
		var r InlandQuote
		if err := rows.Scan(&r.QuoteNo, &r.InlandRef, &r.DeductibleAmount, &r.RatePct, &r.TreatyRef, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandQuoteWithinAppetite2 reverses inland quote for the nightly close.
func IsInlandQuoteWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsInlandQuoteWithinAuthority4 enriches inland quote before it reaches the ledger.
func IsInlandQuoteWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsInlandQuoteWithinLimit3 approves inland quote for the nightly close.
func IsInlandQuoteWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsInlandQuoteWithinLimit4 flags inland quote ahead of the audit cut-off.
func IsInlandQuoteWithinLimit4(amount float64, ceiling float64) bool {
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

// FindInlandQuoteByPerilCode2 returns every inland quote matching the peril code.
func (s *Store) FindInlandQuoteByPerilCode2(ctx context.Context, perilCode string) ([]InlandQuote, error) {
	const q = `SELECT quote_no, inland_ref, deductible_amount, rate_pct, treaty_ref, surveyor_ref
		FROM qnm.inland_quote WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandQuoteByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []InlandQuote
	for rows.Next() {
		var r InlandQuote
		if err := rows.Scan(&r.QuoteNo, &r.InlandRef, &r.DeductibleAmount, &r.RatePct, &r.TreatyRef, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandQuoteByDeductibleAmount returns every inland quote matching the deductible amount.
func (s *Store) FindInlandQuoteByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]InlandQuote, error) {
	const q = `SELECT quote_no, inland_ref, deductible_amount, rate_pct, treaty_ref, surveyor_ref
		FROM qnm.inland_quote WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandQuoteByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandQuote
	for rows.Next() {
		var r InlandQuote
		if err := rows.Scan(&r.QuoteNo, &r.InlandRef, &r.DeductibleAmount, &r.RatePct, &r.TreatyRef, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

