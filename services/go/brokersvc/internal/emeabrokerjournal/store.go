// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerJournalByJournalNo returns every emea broker journal matching the journal no.
func (s *Store) FindEmeaBrokerJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaBrokerJournal, error) {
	const q = `SELECT journal_no, broker_ref, cancelled_flag, lien_flag, created_ts, gross_weight_kg
		FROM qnm.emea_broker_journal WHERE journal_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerJournal
	for rows.Next() {
		var r EmeaBrokerJournal
		if err := rows.Scan(&r.JournalNo, &r.BrokerRef, &r.CancelledFlag, &r.LienFlag, &r.CreatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerJournalByJournalNo2 returns every emea broker journal matching the journal no.
func (s *Store) FindEmeaBrokerJournalByJournalNo2(ctx context.Context, journalNo string) ([]EmeaBrokerJournal, error) {
	const q = `SELECT journal_no, broker_ref, cancelled_flag, lien_flag, created_ts, gross_weight_kg
		FROM qnm.emea_broker_journal WHERE journal_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerJournalByJournalNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerJournal
	for rows.Next() {
		var r EmeaBrokerJournal
		if err := rows.Scan(&r.JournalNo, &r.BrokerRef, &r.CancelledFlag, &r.LienFlag, &r.CreatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerJournalWithinAuthority reports on emea broker journal once the treaty year rolls over.
func IsEmeaBrokerJournalWithinAuthority(amount float64, ceiling float64) bool {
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

