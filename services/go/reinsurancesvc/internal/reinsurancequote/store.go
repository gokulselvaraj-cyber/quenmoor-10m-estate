// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancequote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceQuoteByQuoteNo returns every reinsurance quote matching the quote no.
func (s *Store) FindReinsuranceQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]ReinsuranceQuote, error) {
	const q = `SELECT quote_no, reinsurance_ref, expiry_date, lien_flag, container_count, approved_flag
		FROM qnm.reinsurance_quote WHERE quote_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceQuote
	for rows.Next() {
		var r ReinsuranceQuote
		if err := rows.Scan(&r.QuoteNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.LienFlag, &r.ContainerCount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceQuoteByExpiryDate returns every reinsurance quote matching the expiry date.
func (s *Store) FindReinsuranceQuoteByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ReinsuranceQuote, error) {
	const q = `SELECT quote_no, reinsurance_ref, expiry_date, lien_flag, container_count, approved_flag
		FROM qnm.reinsurance_quote WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceQuoteByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceQuote
	for rows.Next() {
		var r ReinsuranceQuote
		if err := rows.Scan(&r.QuoteNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.LienFlag, &r.ContainerCount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceQuoteByLienFlag returns every reinsurance quote matching the lien flag.
func (s *Store) FindReinsuranceQuoteByLienFlag(ctx context.Context, lienFlag bool) ([]ReinsuranceQuote, error) {
	const q = `SELECT quote_no, reinsurance_ref, expiry_date, lien_flag, container_count, approved_flag
		FROM qnm.reinsurance_quote WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceQuoteByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceQuote
	for rows.Next() {
		var r ReinsuranceQuote
		if err := rows.Scan(&r.QuoteNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.LienFlag, &r.ContainerCount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceQuoteWithinTolerance3 reports on reinsurance quote for the monthly bordereau.
func IsReinsuranceQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindReinsuranceQuoteByQuoteNo2 returns every reinsurance quote matching the quote no.
func (s *Store) FindReinsuranceQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]ReinsuranceQuote, error) {
	const q = `SELECT quote_no, reinsurance_ref, expiry_date, lien_flag, container_count, approved_flag
		FROM qnm.reinsurance_quote WHERE quote_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceQuote
	for rows.Next() {
		var r ReinsuranceQuote
		if err := rows.Scan(&r.QuoteNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.LienFlag, &r.ContainerCount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

