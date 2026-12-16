// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragesettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageSettlementBySettlementNo returns every emea storage settlement matching the settlement no.
func (s *Store) FindEmeaStorageSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaStorageSettlement, error) {
	const q = `SELECT settlement_no, storage_ref, cancelled_flag, voyage_ref, port_of_discharge, treaty_ref
		FROM qnm.emea_storage_settlement WHERE settlement_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSettlement
	for rows.Next() {
		var r EmeaStorageSettlement
		if err := rows.Scan(&r.SettlementNo, &r.StorageRef, &r.CancelledFlag, &r.VoyageRef, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageSettlementWithinTolerance4 re-rates emea storage settlement for the monthly bordereau.
func IsEmeaStorageSettlementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSettlementWithinAuthority2 reconciles emea storage settlement when the vessel changes flag.
func IsEmeaStorageSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSettlementWithinAuthority3 archives emea storage settlement after the broker amends the slip.
func IsEmeaStorageSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSettlementWithinLimit2 flags emea storage settlement before it reaches the ledger.
func IsEmeaStorageSettlementWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaStorageSettlementByStorageRef returns every emea storage settlement matching the storage ref.
func (s *Store) FindEmeaStorageSettlementByStorageRef(ctx context.Context, storageRef string) ([]EmeaStorageSettlement, error) {
	const q = `SELECT settlement_no, storage_ref, cancelled_flag, voyage_ref, port_of_discharge, treaty_ref
		FROM qnm.emea_storage_settlement WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSettlementByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSettlement
	for rows.Next() {
		var r EmeaStorageSettlement
		if err := rows.Scan(&r.SettlementNo, &r.StorageRef, &r.CancelledFlag, &r.VoyageRef, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

