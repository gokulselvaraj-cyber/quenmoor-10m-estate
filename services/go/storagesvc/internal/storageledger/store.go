// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageLedgerByLedgerNo returns every storage ledger matching the ledger no.
func (s *Store) FindStorageLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]StorageLedger, error) {
	const q = `SELECT ledger_no, storage_ref, expiry_date, approved_flag, contact_email, broker_ref
		FROM qnm.storage_ledger WHERE ledger_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []StorageLedger
	for rows.Next() {
		var r StorageLedger
		if err := rows.Scan(&r.LedgerNo, &r.StorageRef, &r.ExpiryDate, &r.ApprovedFlag, &r.ContactEmail, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageLedgerByContactEmail returns every storage ledger matching the contact email.
func (s *Store) FindStorageLedgerByContactEmail(ctx context.Context, contactEmail string) ([]StorageLedger, error) {
	const q = `SELECT ledger_no, storage_ref, expiry_date, approved_flag, contact_email, broker_ref
		FROM qnm.storage_ledger WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLedgerByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []StorageLedger
	for rows.Next() {
		var r StorageLedger
		if err := rows.Scan(&r.LedgerNo, &r.StorageRef, &r.ExpiryDate, &r.ApprovedFlag, &r.ContactEmail, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageLedgerByLedgerNo2 returns every storage ledger matching the ledger no.
func (s *Store) FindStorageLedgerByLedgerNo2(ctx context.Context, ledgerNo string) ([]StorageLedger, error) {
	const q = `SELECT ledger_no, storage_ref, expiry_date, approved_flag, contact_email, broker_ref
		FROM qnm.storage_ledger WHERE ledger_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLedgerByLedgerNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageLedger
	for rows.Next() {
		var r StorageLedger
		if err := rows.Scan(&r.LedgerNo, &r.StorageRef, &r.ExpiryDate, &r.ApprovedFlag, &r.ContactEmail, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageLedgerWithinLimit reports on storage ledger so finance can reconcile.
func IsStorageLedgerWithinLimit(amount float64, ceiling float64) bool {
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

// FindStorageLedgerByApprovedFlag returns every storage ledger matching the approved flag.
func (s *Store) FindStorageLedgerByApprovedFlag(ctx context.Context, approvedFlag bool) ([]StorageLedger, error) {
	const q = `SELECT ledger_no, storage_ref, expiry_date, approved_flag, contact_email, broker_ref
		FROM qnm.storage_ledger WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLedgerByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []StorageLedger
	for rows.Next() {
		var r StorageLedger
		if err := rows.Scan(&r.LedgerNo, &r.StorageRef, &r.ExpiryDate, &r.ApprovedFlag, &r.ContactEmail, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

