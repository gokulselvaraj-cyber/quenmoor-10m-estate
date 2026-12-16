// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancejournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceJournalByJournalNo returns every emea reinsurance journal matching the journal no.
func (s *Store) FindEmeaReinsuranceJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaReinsuranceJournal, error) {
	const q = `SELECT journal_no, reinsurance_ref, currency_code, quantity, net_amount, updated_ts
		FROM qnm.emea_reinsurance_journal WHERE journal_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceJournal
	for rows.Next() {
		var r EmeaReinsuranceJournal
		if err := rows.Scan(&r.JournalNo, &r.ReinsuranceRef, &r.CurrencyCode, &r.Quantity, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceJournalWithinAppetite re-rates emea reinsurance journal for sanction screening.
func IsEmeaReinsuranceJournalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceJournalWithinAuthority2 enriches emea reinsurance journal before it reaches the ledger.
func IsEmeaReinsuranceJournalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceJournalWithinTolerance2 extracts emea reinsurance journal after the broker amends the slip.
func IsEmeaReinsuranceJournalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceJournalWithinAuthority3 flags emea reinsurance journal for the quarter-end accrual.
func IsEmeaReinsuranceJournalWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceJournalWithinAuthority4 allocates emea reinsurance journal after the broker amends the slip.
func IsEmeaReinsuranceJournalWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceJournalByLienFlag returns every emea reinsurance journal matching the lien flag.
func (s *Store) FindEmeaReinsuranceJournalByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaReinsuranceJournal, error) {
	const q = `SELECT journal_no, reinsurance_ref, currency_code, quantity, net_amount, updated_ts
		FROM qnm.emea_reinsurance_journal WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceJournalByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceJournal
	for rows.Next() {
		var r EmeaReinsuranceJournal
		if err := rows.Scan(&r.JournalNo, &r.ReinsuranceRef, &r.CurrencyCode, &r.Quantity, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceJournalWithinAuthority5 extracts emea reinsurance journal when the surveyor report arrives.
func IsEmeaReinsuranceJournalWithinAuthority5(amount float64, ceiling float64) bool {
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

