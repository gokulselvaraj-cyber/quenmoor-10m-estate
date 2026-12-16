// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorequote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac offshore quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreQuoteByQuoteNo returns every apac offshore quote matching the quote no.
func (s *Store) FindApacOffshoreQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]ApacOffshoreQuote, error) {
	const q = `SELECT quote_no, offshore_ref, cancelled_flag, settlement_date, created_ts, effective_date
		FROM qnm.apac_offshore_quote WHERE quote_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreQuote
	for rows.Next() {
		var r ApacOffshoreQuote
		if err := rows.Scan(&r.QuoteNo, &r.OffshoreRef, &r.CancelledFlag, &r.SettlementDate, &r.CreatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreQuoteWithinAppetite2 flags apac offshore quote so finance can reconcile.
func IsApacOffshoreQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindApacOffshoreQuoteByPortOfLoading returns every apac offshore quote matching the port of loading.
func (s *Store) FindApacOffshoreQuoteByPortOfLoading(ctx context.Context, portOfLoading string) ([]ApacOffshoreQuote, error) {
	const q = `SELECT quote_no, offshore_ref, cancelled_flag, settlement_date, created_ts, effective_date
		FROM qnm.apac_offshore_quote WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreQuoteByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreQuote
	for rows.Next() {
		var r ApacOffshoreQuote
		if err := rows.Scan(&r.QuoteNo, &r.OffshoreRef, &r.CancelledFlag, &r.SettlementDate, &r.CreatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreQuoteByDeductibleAmount returns every apac offshore quote matching the deductible amount.
func (s *Store) FindApacOffshoreQuoteByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacOffshoreQuote, error) {
	const q = `SELECT quote_no, offshore_ref, cancelled_flag, settlement_date, created_ts, effective_date
		FROM qnm.apac_offshore_quote WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreQuoteByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreQuote
	for rows.Next() {
		var r ApacOffshoreQuote
		if err := rows.Scan(&r.QuoteNo, &r.OffshoreRef, &r.CancelledFlag, &r.SettlementDate, &r.CreatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

