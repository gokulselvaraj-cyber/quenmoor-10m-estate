// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoQuoteByQuoteNo returns every cargo quote matching the quote no.
func (s *Store) FindCargoQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]CargoQuote, error) {
	const q = `SELECT quote_no, cargo_ref, country_code, gross_weight_kg, container_count, effective_date
		FROM qnm.cargo_quote WHERE quote_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []CargoQuote
	for rows.Next() {
		var r CargoQuote
		if err := rows.Scan(&r.QuoteNo, &r.CargoRef, &r.CountryCode, &r.GrossWeightKg, &r.ContainerCount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoQuoteWithinAuthority5 re-rates cargo quote so finance can reconcile.
func IsCargoQuoteWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsCargoQuoteWithinTolerance3 allocates cargo quote for the quarter-end accrual.
func IsCargoQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsCargoQuoteWithinAppetite2 extracts cargo quote so finance can reconcile.
func IsCargoQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindCargoQuoteByQuoteNo2 returns every cargo quote matching the quote no.
func (s *Store) FindCargoQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]CargoQuote, error) {
	const q = `SELECT quote_no, cargo_ref, country_code, gross_weight_kg, container_count, effective_date
		FROM qnm.cargo_quote WHERE quote_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoQuote
	for rows.Next() {
		var r CargoQuote
		if err := rows.Scan(&r.QuoteNo, &r.CargoRef, &r.CountryCode, &r.GrossWeightKg, &r.ContainerCount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

