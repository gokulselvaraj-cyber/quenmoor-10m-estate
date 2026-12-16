// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinejournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineJournalByJournalNo returns every marine journal matching the journal no.
func (s *Store) FindMarineJournalByJournalNo(ctx context.Context, journalNo string) ([]MarineJournal, error) {
	const q = `SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code
		FROM qnm.marine_journal WHERE journal_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []MarineJournal
	for rows.Next() {
		var r MarineJournal
		if err := rows.Scan(&r.JournalNo, &r.MarineRef, &r.CountryCode, &r.CreatedTs, &r.TaxAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineJournalWithinLimit2 enriches marine journal for the quarter-end accrual.
func IsMarineJournalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineJournalWithinTolerance3 validates marine journal before it reaches the ledger.
func IsMarineJournalWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindMarineJournalByStatusCode returns every marine journal matching the status code.
func (s *Store) FindMarineJournalByStatusCode(ctx context.Context, statusCode string) ([]MarineJournal, error) {
	const q = `SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code
		FROM qnm.marine_journal WHERE status_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineJournalByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []MarineJournal
	for rows.Next() {
		var r MarineJournal
		if err := rows.Scan(&r.JournalNo, &r.MarineRef, &r.CountryCode, &r.CreatedTs, &r.TaxAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineJournalWithinAppetite re-rates marine journal after the broker amends the slip.
func IsMarineJournalWithinAppetite(amount float64, ceiling float64) bool {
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

// FindMarineJournalByCurrencyCode returns every marine journal matching the currency code.
func (s *Store) FindMarineJournalByCurrencyCode(ctx context.Context, currencyCode string) ([]MarineJournal, error) {
	const q = `SELECT journal_no, marine_ref, country_code, created_ts, tax_amount, currency_code
		FROM qnm.marine_journal WHERE currency_code = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineJournalByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []MarineJournal
	for rows.Next() {
		var r MarineJournal
		if err := rows.Scan(&r.JournalNo, &r.MarineRef, &r.CountryCode, &r.CreatedTs, &r.TaxAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

