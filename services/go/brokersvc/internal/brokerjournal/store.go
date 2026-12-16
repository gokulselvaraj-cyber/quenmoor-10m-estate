// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerJournalByJournalNo returns every broker journal matching the journal no.
func (s *Store) FindBrokerJournalByJournalNo(ctx context.Context, journalNo string) ([]BrokerJournal, error) {
	const q = `SELECT journal_no, broker_ref, insured_name, treaty_ref, gross_weight_kg, lien_flag
		FROM qnm.broker_journal WHERE journal_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerJournal
	for rows.Next() {
		var r BrokerJournal
		if err := rows.Scan(&r.JournalNo, &r.BrokerRef, &r.InsuredName, &r.TreatyRef, &r.GrossWeightKg, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerJournalWithinAuthority reverses broker journal ahead of the audit cut-off.
func IsBrokerJournalWithinAuthority(amount float64, ceiling float64) bool {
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

// FindBrokerJournalByTreatyRef returns every broker journal matching the treaty ref.
func (s *Store) FindBrokerJournalByTreatyRef(ctx context.Context, treatyRef string) ([]BrokerJournal, error) {
	const q = `SELECT journal_no, broker_ref, insured_name, treaty_ref, gross_weight_kg, lien_flag
		FROM qnm.broker_journal WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerJournalByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerJournal
	for rows.Next() {
		var r BrokerJournal
		if err := rows.Scan(&r.JournalNo, &r.BrokerRef, &r.InsuredName, &r.TreatyRef, &r.GrossWeightKg, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerJournalByJournalNo2 returns every broker journal matching the journal no.
func (s *Store) FindBrokerJournalByJournalNo2(ctx context.Context, journalNo string) ([]BrokerJournal, error) {
	const q = `SELECT journal_no, broker_ref, insured_name, treaty_ref, gross_weight_kg, lien_flag
		FROM qnm.broker_journal WHERE journal_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerJournalByJournalNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerJournal
	for rows.Next() {
		var r BrokerJournal
		if err := rows.Scan(&r.JournalNo, &r.BrokerRef, &r.InsuredName, &r.TreatyRef, &r.GrossWeightKg, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

