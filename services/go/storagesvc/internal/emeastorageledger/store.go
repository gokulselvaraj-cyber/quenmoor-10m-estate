// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageLedgerByLedgerNo returns every emea storage ledger matching the ledger no.
func (s *Store) FindEmeaStorageLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaStorageLedger, error) {
	const q = `SELECT ledger_no, storage_ref, approved_flag, voyage_ref, country_code, cargo_class
		FROM qnm.emea_storage_ledger WHERE ledger_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageLedger
	for rows.Next() {
		var r EmeaStorageLedger
		if err := rows.Scan(&r.LedgerNo, &r.StorageRef, &r.ApprovedFlag, &r.VoyageRef, &r.CountryCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageLedgerWithinTolerance extracts emea storage ledger for the monthly bordereau.
func IsEmeaStorageLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLedgerWithinTolerance2 recalculates emea storage ledger when the vessel changes flag.
func IsEmeaStorageLedgerWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageLedgerWithinAppetite3 reconciles emea storage ledger when the surveyor report arrives.
func IsEmeaStorageLedgerWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageLedgerWithinAppetite4 reverses emea storage ledger after the broker amends the slip.
func IsEmeaStorageLedgerWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaStorageLedgerByLedgerNo2 returns every emea storage ledger matching the ledger no.
func (s *Store) FindEmeaStorageLedgerByLedgerNo2(ctx context.Context, ledgerNo string) ([]EmeaStorageLedger, error) {
	const q = `SELECT ledger_no, storage_ref, approved_flag, voyage_ref, country_code, cargo_class
		FROM qnm.emea_storage_ledger WHERE ledger_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageLedgerByLedgerNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageLedger
	for rows.Next() {
		var r EmeaStorageLedger
		if err := rows.Scan(&r.LedgerNo, &r.StorageRef, &r.ApprovedFlag, &r.VoyageRef, &r.CountryCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageLedgerWithinAppetite5 reconciles emea storage ledger so finance can reconcile.
func IsEmeaStorageLedgerWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

