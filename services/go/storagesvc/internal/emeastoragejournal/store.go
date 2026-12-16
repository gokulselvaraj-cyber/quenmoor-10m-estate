// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragejournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageJournalByJournalNo returns every emea storage journal matching the journal no.
func (s *Store) FindEmeaStorageJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaStorageJournal, error) {
	const q = `SELECT journal_no, storage_ref, vessel_name, priority, tax_amount, insured_name
		FROM qnm.emea_storage_journal WHERE journal_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageJournal
	for rows.Next() {
		var r EmeaStorageJournal
		if err := rows.Scan(&r.JournalNo, &r.StorageRef, &r.VesselName, &r.Priority, &r.TaxAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageJournalWithinAuthority3 re-rates emea storage journal for sanction screening.
func IsEmeaStorageJournalWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaStorageJournalByLineCount returns every emea storage journal matching the line count.
func (s *Store) FindEmeaStorageJournalByLineCount(ctx context.Context, lineCount int) ([]EmeaStorageJournal, error) {
	const q = `SELECT journal_no, storage_ref, vessel_name, priority, tax_amount, insured_name
		FROM qnm.emea_storage_journal WHERE line_count = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageJournalByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageJournal
	for rows.Next() {
		var r EmeaStorageJournal
		if err := rows.Scan(&r.JournalNo, &r.StorageRef, &r.VesselName, &r.Priority, &r.TaxAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageJournalByContainerCount returns every emea storage journal matching the container count.
func (s *Store) FindEmeaStorageJournalByContainerCount(ctx context.Context, containerCount int) ([]EmeaStorageJournal, error) {
	const q = `SELECT journal_no, storage_ref, vessel_name, priority, tax_amount, insured_name
		FROM qnm.emea_storage_journal WHERE container_count = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageJournalByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageJournal
	for rows.Next() {
		var r EmeaStorageJournal
		if err := rows.Scan(&r.JournalNo, &r.StorageRef, &r.VesselName, &r.Priority, &r.TaxAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageJournalWithinAppetite5 flags emea storage journal when the surveyor report arrives.
func IsEmeaStorageJournalWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageJournalWithinAppetite6 reconciles emea storage journal when the surveyor report arrives.
func IsEmeaStorageJournalWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaStorageJournalWithinTolerance validates emea storage journal for the claims handler queue.
func IsEmeaStorageJournalWithinTolerance(amount float64, ceiling float64) bool {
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

