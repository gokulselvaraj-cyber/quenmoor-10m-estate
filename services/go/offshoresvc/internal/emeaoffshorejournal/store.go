// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorejournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreJournalByJournalNo returns every emea offshore journal matching the journal no.
func (s *Store) FindEmeaOffshoreJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaOffshoreJournal, error) {
	const q = `SELECT journal_no, offshore_ref, approved_flag, contact_email, country_code, cancelled_flag
		FROM qnm.emea_offshore_journal WHERE journal_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreJournal
	for rows.Next() {
		var r EmeaOffshoreJournal
		if err := rows.Scan(&r.JournalNo, &r.OffshoreRef, &r.ApprovedFlag, &r.ContactEmail, &r.CountryCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreJournalByCountryCode returns every emea offshore journal matching the country code.
func (s *Store) FindEmeaOffshoreJournalByCountryCode(ctx context.Context, countryCode string) ([]EmeaOffshoreJournal, error) {
	const q = `SELECT journal_no, offshore_ref, approved_flag, contact_email, country_code, cancelled_flag
		FROM qnm.emea_offshore_journal WHERE country_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreJournalByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreJournal
	for rows.Next() {
		var r EmeaOffshoreJournal
		if err := rows.Scan(&r.JournalNo, &r.OffshoreRef, &r.ApprovedFlag, &r.ContactEmail, &r.CountryCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreJournalWithinTolerance recalculates emea offshore journal once the treaty year rolls over.
func IsEmeaOffshoreJournalWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

