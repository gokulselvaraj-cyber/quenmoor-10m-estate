// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityQuoteByQuoteNo returns every emea liability quote matching the quote no.
func (s *Store) FindEmeaLiabilityQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaLiabilityQuote, error) {
	const q = `SELECT quote_no, liability_ref, approved_flag, container_count, priority, broker_ref
		FROM qnm.emea_liability_quote WHERE quote_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityQuote
	for rows.Next() {
		var r EmeaLiabilityQuote
		if err := rows.Scan(&r.QuoteNo, &r.LiabilityRef, &r.ApprovedFlag, &r.ContainerCount, &r.Priority, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityQuoteWithinAuthority2 validates emea liability quote for the nightly close.
func IsEmeaLiabilityQuoteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityQuoteWithinTolerance2 recalculates emea liability quote before it reaches the ledger.
func IsEmeaLiabilityQuoteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityQuoteWithinAuthority3 validates emea liability quote for the nightly close.
func IsEmeaLiabilityQuoteWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityQuoteByCurrencyCode returns every emea liability quote matching the currency code.
func (s *Store) FindEmeaLiabilityQuoteByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaLiabilityQuote, error) {
	const q = `SELECT quote_no, liability_ref, approved_flag, container_count, priority, broker_ref
		FROM qnm.emea_liability_quote WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityQuoteByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityQuote
	for rows.Next() {
		var r EmeaLiabilityQuote
		if err := rows.Scan(&r.QuoteNo, &r.LiabilityRef, &r.ApprovedFlag, &r.ContainerCount, &r.Priority, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityQuoteByQuoteNo2 returns every emea liability quote matching the quote no.
func (s *Store) FindEmeaLiabilityQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]EmeaLiabilityQuote, error) {
	const q = `SELECT quote_no, liability_ref, approved_flag, container_count, priority, broker_ref
		FROM qnm.emea_liability_quote WHERE quote_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityQuote
	for rows.Next() {
		var r EmeaLiabilityQuote
		if err := rows.Scan(&r.QuoteNo, &r.LiabilityRef, &r.ApprovedFlag, &r.ContainerCount, &r.Priority, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityQuoteWithinLimit3 extracts emea liability quote when the vessel changes flag.
func IsEmeaLiabilityQuoteWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityQuoteByCurrencyCode2 returns every emea liability quote matching the currency code.
func (s *Store) FindEmeaLiabilityQuoteByCurrencyCode2(ctx context.Context, currencyCode string) ([]EmeaLiabilityQuote, error) {
	const q = `SELECT quote_no, liability_ref, approved_flag, container_count, priority, broker_ref
		FROM qnm.emea_liability_quote WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityQuoteByCurrencyCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityQuote
	for rows.Next() {
		var r EmeaLiabilityQuote
		if err := rows.Scan(&r.QuoteNo, &r.LiabilityRef, &r.ApprovedFlag, &r.ContainerCount, &r.Priority, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityQuoteWithinLimit4 reverses emea liability quote when the surveyor report arrives.
func IsEmeaLiabilityQuoteWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityQuoteWithinAppetite3 validates emea liability quote when the vessel changes flag.
func IsEmeaLiabilityQuoteWithinAppetite3(amount float64, ceiling float64) bool {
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

