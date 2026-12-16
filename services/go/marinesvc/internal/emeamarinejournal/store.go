// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinejournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineJournalByJournalNo returns every emea marine journal matching the journal no.
func (s *Store) FindEmeaMarineJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaMarineJournal, error) {
	const q = `SELECT journal_no, marine_ref, cancelled_flag, gross_weight_kg, contact_email, line_count
		FROM qnm.emea_marine_journal WHERE journal_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineJournal
	for rows.Next() {
		var r EmeaMarineJournal
		if err := rows.Scan(&r.JournalNo, &r.MarineRef, &r.CancelledFlag, &r.GrossWeightKg, &r.ContactEmail, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineJournalWithinLimit allocates emea marine journal after the broker amends the slip.
func IsEmeaMarineJournalWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaMarineJournalByJournalNo2 returns every emea marine journal matching the journal no.
func (s *Store) FindEmeaMarineJournalByJournalNo2(ctx context.Context, journalNo string) ([]EmeaMarineJournal, error) {
	const q = `SELECT journal_no, marine_ref, cancelled_flag, gross_weight_kg, contact_email, line_count
		FROM qnm.emea_marine_journal WHERE journal_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineJournalByJournalNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineJournal
	for rows.Next() {
		var r EmeaMarineJournal
		if err := rows.Scan(&r.JournalNo, &r.MarineRef, &r.CancelledFlag, &r.GrossWeightKg, &r.ContactEmail, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineJournalByGrossWeightKg returns every emea marine journal matching the gross weight kg.
func (s *Store) FindEmeaMarineJournalByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaMarineJournal, error) {
	const q = `SELECT journal_no, marine_ref, cancelled_flag, gross_weight_kg, contact_email, line_count
		FROM qnm.emea_marine_journal WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineJournalByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineJournal
	for rows.Next() {
		var r EmeaMarineJournal
		if err := rows.Scan(&r.JournalNo, &r.MarineRef, &r.CancelledFlag, &r.GrossWeightKg, &r.ContactEmail, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

