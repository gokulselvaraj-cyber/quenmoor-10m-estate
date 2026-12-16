// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandjournal

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads inland journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandJournalByJournalNo returns every inland journal matching the journal no.
func (s *Store) FindInlandJournalByJournalNo(ctx context.Context, journalNo string) ([]InlandJournal, error) {
	const q = `SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount
		FROM qnm.inland_journal WHERE journal_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []InlandJournal
	for rows.Next() {
		var r InlandJournal
		if err := rows.Scan(&r.JournalNo, &r.InlandRef, &r.EffectiveDate, &r.SurveyorRef, &r.CargoClass, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandJournalByCancelledFlag returns every inland journal matching the cancelled flag.
func (s *Store) FindInlandJournalByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]InlandJournal, error) {
	const q = `SELECT journal_no, inland_ref, effective_date, surveyor_ref, cargo_class, net_amount
		FROM qnm.inland_journal WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindInlandJournalByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []InlandJournal
	for rows.Next() {
		var r InlandJournal
		if err := rows.Scan(&r.JournalNo, &r.InlandRef, &r.EffectiveDate, &r.SurveyorRef, &r.CargoClass, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

