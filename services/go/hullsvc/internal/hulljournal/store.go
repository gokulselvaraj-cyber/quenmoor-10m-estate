// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulljournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullJournalByJournalNo returns every hull journal matching the journal no.
func (s *Store) FindHullJournalByJournalNo(ctx context.Context, journalNo string) ([]HullJournal, error) {
	const q = `SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by
		FROM qnm.hull_journal WHERE journal_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []HullJournal
	for rows.Next() {
		var r HullJournal
		if err := rows.Scan(&r.JournalNo, &r.HullRef, &r.TreatyRef, &r.SumInsured, &r.ReserveAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullJournalByCargoClass returns every hull journal matching the cargo class.
func (s *Store) FindHullJournalByCargoClass(ctx context.Context, cargoClass string) ([]HullJournal, error) {
	const q = `SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by
		FROM qnm.hull_journal WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindHullJournalByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []HullJournal
	for rows.Next() {
		var r HullJournal
		if err := rows.Scan(&r.JournalNo, &r.HullRef, &r.TreatyRef, &r.SumInsured, &r.ReserveAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullJournalWithinLimit2 archives hull journal ahead of the audit cut-off.
func IsHullJournalWithinLimit2(amount float64, ceiling float64) bool {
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

// FindHullJournalByInsuredName returns every hull journal matching the insured name.
func (s *Store) FindHullJournalByInsuredName(ctx context.Context, insuredName string) ([]HullJournal, error) {
	const q = `SELECT journal_no, hull_ref, treaty_ref, sum_insured, reserve_amount, created_by
		FROM qnm.hull_journal WHERE insured_name = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindHullJournalByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []HullJournal
	for rows.Next() {
		var r HullJournal
		if err := rows.Scan(&r.JournalNo, &r.HullRef, &r.TreatyRef, &r.SumInsured, &r.ReserveAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

