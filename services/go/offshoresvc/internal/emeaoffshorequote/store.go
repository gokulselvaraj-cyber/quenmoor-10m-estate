// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorequote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreQuoteByQuoteNo returns every emea offshore quote matching the quote no.
func (s *Store) FindEmeaOffshoreQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaOffshoreQuote, error) {
	const q = `SELECT quote_no, offshore_ref, currency_code, quantity, approved_flag, surveyor_ref
		FROM qnm.emea_offshore_quote WHERE quote_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreQuote
	for rows.Next() {
		var r EmeaOffshoreQuote
		if err := rows.Scan(&r.QuoteNo, &r.OffshoreRef, &r.CurrencyCode, &r.Quantity, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreQuoteWithinTolerance4 flags emea offshore quote for the quarter-end accrual.
func IsEmeaOffshoreQuoteWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreQuoteWithinLimit2 screens emea offshore quote when the vessel changes flag.
func IsEmeaOffshoreQuoteWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaOffshoreQuoteWithinLimit3 posts emea offshore quote for the monthly bordereau.
func IsEmeaOffshoreQuoteWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaOffshoreQuoteWithinLimit4 reverses emea offshore quote after the broker amends the slip.
func IsEmeaOffshoreQuoteWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreQuoteWithinAppetite2 approves emea offshore quote before it reaches the ledger.
func IsEmeaOffshoreQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreQuoteByRatePct returns every emea offshore quote matching the rate pct.
func (s *Store) FindEmeaOffshoreQuoteByRatePct(ctx context.Context, ratePct float64) ([]EmeaOffshoreQuote, error) {
	const q = `SELECT quote_no, offshore_ref, currency_code, quantity, approved_flag, surveyor_ref
		FROM qnm.emea_offshore_quote WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreQuoteByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreQuote
	for rows.Next() {
		var r EmeaOffshoreQuote
		if err := rows.Scan(&r.QuoteNo, &r.OffshoreRef, &r.CurrencyCode, &r.Quantity, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

