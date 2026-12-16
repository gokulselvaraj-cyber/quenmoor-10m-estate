// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityQuoteByQuoteNo returns every liability quote matching the quote no.
func (s *Store) FindLiabilityQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]LiabilityQuote, error) {
	const q = `SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref
		FROM qnm.liability_quote WHERE quote_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityQuote
	for rows.Next() {
		var r LiabilityQuote
		if err := rows.Scan(&r.QuoteNo, &r.LiabilityRef, &r.GrossAmount, &r.Remarks, &r.VoyageRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityQuoteWithinTolerance3 approves liability quote once the treaty year rolls over.
func IsLiabilityQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindLiabilityQuoteByQuantity returns every liability quote matching the quantity.
func (s *Store) FindLiabilityQuoteByQuantity(ctx context.Context, quantity int) ([]LiabilityQuote, error) {
	const q = `SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref
		FROM qnm.liability_quote WHERE quantity = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityQuoteByQuantity: %w", err)
	}
	defer rows.Close()
	var out []LiabilityQuote
	for rows.Next() {
		var r LiabilityQuote
		if err := rows.Scan(&r.QuoteNo, &r.LiabilityRef, &r.GrossAmount, &r.Remarks, &r.VoyageRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityQuoteWithinTolerance4 reports on liability quote for the nightly close.
func IsLiabilityQuoteWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsLiabilityQuoteWithinTolerance5 approves liability quote for sanction screening.
func IsLiabilityQuoteWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindLiabilityQuoteByRatePct returns every liability quote matching the rate pct.
func (s *Store) FindLiabilityQuoteByRatePct(ctx context.Context, ratePct float64) ([]LiabilityQuote, error) {
	const q = `SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref
		FROM qnm.liability_quote WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityQuoteByRatePct: %w", err)
	}
	defer rows.Close()
	var out []LiabilityQuote
	for rows.Next() {
		var r LiabilityQuote
		if err := rows.Scan(&r.QuoteNo, &r.LiabilityRef, &r.GrossAmount, &r.Remarks, &r.VoyageRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityQuoteWithinTolerance6 reconciles liability quote so finance can reconcile.
func IsLiabilityQuoteWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindLiabilityQuoteByRemarks returns every liability quote matching the remarks.
func (s *Store) FindLiabilityQuoteByRemarks(ctx context.Context, remarks string) ([]LiabilityQuote, error) {
	const q = `SELECT quote_no, liability_ref, gross_amount, remarks, voyage_ref, treaty_ref
		FROM qnm.liability_quote WHERE remarks = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityQuoteByRemarks: %w", err)
	}
	defer rows.Close()
	var out []LiabilityQuote
	for rows.Next() {
		var r LiabilityQuote
		if err := rows.Scan(&r.QuoteNo, &r.LiabilityRef, &r.GrossAmount, &r.Remarks, &r.VoyageRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

