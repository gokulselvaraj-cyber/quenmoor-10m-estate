// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityJournalByJournalNo returns every emea liability journal matching the journal no.
func (s *Store) FindEmeaLiabilityJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaLiabilityJournal, error) {
	const q = `SELECT journal_no, liability_ref, created_ts, voyage_ref, expiry_date, broker_ref
		FROM qnm.emea_liability_journal WHERE journal_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityJournal
	for rows.Next() {
		var r EmeaLiabilityJournal
		if err := rows.Scan(&r.JournalNo, &r.LiabilityRef, &r.CreatedTs, &r.VoyageRef, &r.ExpiryDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityJournalByRemarks returns every emea liability journal matching the remarks.
func (s *Store) FindEmeaLiabilityJournalByRemarks(ctx context.Context, remarks string) ([]EmeaLiabilityJournal, error) {
	const q = `SELECT journal_no, liability_ref, created_ts, voyage_ref, expiry_date, broker_ref
		FROM qnm.emea_liability_journal WHERE remarks = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityJournalByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityJournal
	for rows.Next() {
		var r EmeaLiabilityJournal
		if err := rows.Scan(&r.JournalNo, &r.LiabilityRef, &r.CreatedTs, &r.VoyageRef, &r.ExpiryDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityJournalWithinTolerance2 loads emea liability journal when the vessel changes flag.
func IsEmeaLiabilityJournalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityJournalWithinTolerance3 approves emea liability journal before it reaches the ledger.
func IsEmeaLiabilityJournalWithinTolerance3(amount float64, ceiling float64) bool {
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

