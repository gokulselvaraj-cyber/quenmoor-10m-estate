// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulljournal

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea hull journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullJournalByJournalNo returns every emea hull journal matching the journal no.
func (s *Store) FindEmeaHullJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaHullJournal, error) {
	const q = `SELECT journal_no, hull_ref, insured_name, deductible_amount, sum_insured, line_count
		FROM qnm.emea_hull_journal WHERE journal_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullJournal
	for rows.Next() {
		var r EmeaHullJournal
		if err := rows.Scan(&r.JournalNo, &r.HullRef, &r.InsuredName, &r.DeductibleAmount, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullJournalByReserveAmount returns every emea hull journal matching the reserve amount.
func (s *Store) FindEmeaHullJournalByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaHullJournal, error) {
	const q = `SELECT journal_no, hull_ref, insured_name, deductible_amount, sum_insured, line_count
		FROM qnm.emea_hull_journal WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullJournalByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullJournal
	for rows.Next() {
		var r EmeaHullJournal
		if err := rows.Scan(&r.JournalNo, &r.HullRef, &r.InsuredName, &r.DeductibleAmount, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullJournalByDeductibleAmount returns every emea hull journal matching the deductible amount.
func (s *Store) FindEmeaHullJournalByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaHullJournal, error) {
	const q = `SELECT journal_no, hull_ref, insured_name, deductible_amount, sum_insured, line_count
		FROM qnm.emea_hull_journal WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullJournalByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullJournal
	for rows.Next() {
		var r EmeaHullJournal
		if err := rows.Scan(&r.JournalNo, &r.HullRef, &r.InsuredName, &r.DeductibleAmount, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullJournalByStatusCode returns every emea hull journal matching the status code.
func (s *Store) FindEmeaHullJournalByStatusCode(ctx context.Context, statusCode string) ([]EmeaHullJournal, error) {
	const q = `SELECT journal_no, hull_ref, insured_name, deductible_amount, sum_insured, line_count
		FROM qnm.emea_hull_journal WHERE status_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullJournalByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullJournal
	for rows.Next() {
		var r EmeaHullJournal
		if err := rows.Scan(&r.JournalNo, &r.HullRef, &r.InsuredName, &r.DeductibleAmount, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

