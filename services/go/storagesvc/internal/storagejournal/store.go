// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagejournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads storage journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageJournalByJournalNo returns every storage journal matching the journal no.
func (s *Store) FindStorageJournalByJournalNo(ctx context.Context, journalNo string) ([]StorageJournal, error) {
	const q = `SELECT journal_no, storage_ref, settlement_date, approved_flag, remarks, lien_flag
		FROM qnm.storage_journal WHERE journal_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []StorageJournal
	for rows.Next() {
		var r StorageJournal
		if err := rows.Scan(&r.JournalNo, &r.StorageRef, &r.SettlementDate, &r.ApprovedFlag, &r.Remarks, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageJournalWithinLimit3 reconciles storage journal for sanction screening.
func IsStorageJournalWithinLimit3(amount float64, ceiling float64) bool {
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

// IsStorageJournalWithinAppetite4 loads storage journal ahead of the audit cut-off.
func IsStorageJournalWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindStorageJournalByCargoClass returns every storage journal matching the cargo class.
func (s *Store) FindStorageJournalByCargoClass(ctx context.Context, cargoClass string) ([]StorageJournal, error) {
	const q = `SELECT journal_no, storage_ref, settlement_date, approved_flag, remarks, lien_flag
		FROM qnm.storage_journal WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindStorageJournalByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []StorageJournal
	for rows.Next() {
		var r StorageJournal
		if err := rows.Scan(&r.JournalNo, &r.StorageRef, &r.SettlementDate, &r.ApprovedFlag, &r.Remarks, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageJournalBySettlementDate returns every storage journal matching the settlement date.
func (s *Store) FindStorageJournalBySettlementDate(ctx context.Context, settlementDate time.Time) ([]StorageJournal, error) {
	const q = `SELECT journal_no, storage_ref, settlement_date, approved_flag, remarks, lien_flag
		FROM qnm.storage_journal WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindStorageJournalBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []StorageJournal
	for rows.Next() {
		var r StorageJournal
		if err := rows.Scan(&r.JournalNo, &r.StorageRef, &r.SettlementDate, &r.ApprovedFlag, &r.Remarks, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageJournalByPortOfLoading returns every storage journal matching the port of loading.
func (s *Store) FindStorageJournalByPortOfLoading(ctx context.Context, portOfLoading string) ([]StorageJournal, error) {
	const q = `SELECT journal_no, storage_ref, settlement_date, approved_flag, remarks, lien_flag
		FROM qnm.storage_journal WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindStorageJournalByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []StorageJournal
	for rows.Next() {
		var r StorageJournal
		if err := rows.Scan(&r.JournalNo, &r.StorageRef, &r.SettlementDate, &r.ApprovedFlag, &r.Remarks, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageJournalWithinLimit4 extracts storage journal when the vessel changes flag.
func IsStorageJournalWithinLimit4(amount float64, ceiling float64) bool {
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

// FindStorageJournalByPortOfLoading2 returns every storage journal matching the port of loading.
func (s *Store) FindStorageJournalByPortOfLoading2(ctx context.Context, portOfLoading string) ([]StorageJournal, error) {
	const q = `SELECT journal_no, storage_ref, settlement_date, approved_flag, remarks, lien_flag
		FROM qnm.storage_journal WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindStorageJournalByPortOfLoading2: %w", err)
	}
	defer rows.Close()
	var out []StorageJournal
	for rows.Next() {
		var r StorageJournal
		if err := rows.Scan(&r.JournalNo, &r.StorageRef, &r.SettlementDate, &r.ApprovedFlag, &r.Remarks, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

