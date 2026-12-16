// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagesettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageSettlementBySettlementNo returns every storage settlement matching the settlement no.
func (s *Store) FindStorageSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]StorageSettlement, error) {
	const q = `SELECT settlement_no, storage_ref, country_code, line_count, insured_name, vessel_name
		FROM qnm.storage_settlement WHERE settlement_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []StorageSettlement
	for rows.Next() {
		var r StorageSettlement
		if err := rows.Scan(&r.SettlementNo, &r.StorageRef, &r.CountryCode, &r.LineCount, &r.InsuredName, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageSettlementBySettlementNo2 returns every storage settlement matching the settlement no.
func (s *Store) FindStorageSettlementBySettlementNo2(ctx context.Context, settlementNo string) ([]StorageSettlement, error) {
	const q = `SELECT settlement_no, storage_ref, country_code, line_count, insured_name, vessel_name
		FROM qnm.storage_settlement WHERE settlement_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSettlementBySettlementNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageSettlement
	for rows.Next() {
		var r StorageSettlement
		if err := rows.Scan(&r.SettlementNo, &r.StorageRef, &r.CountryCode, &r.LineCount, &r.InsuredName, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageSettlementByCargoClass returns every storage settlement matching the cargo class.
func (s *Store) FindStorageSettlementByCargoClass(ctx context.Context, cargoClass string) ([]StorageSettlement, error) {
	const q = `SELECT settlement_no, storage_ref, country_code, line_count, insured_name, vessel_name
		FROM qnm.storage_settlement WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSettlementByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []StorageSettlement
	for rows.Next() {
		var r StorageSettlement
		if err := rows.Scan(&r.SettlementNo, &r.StorageRef, &r.CountryCode, &r.LineCount, &r.InsuredName, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageSettlementWithinTolerance4 loads storage settlement before it reaches the ledger.
func IsStorageSettlementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinTolerance5 re-rates storage settlement so finance can reconcile.
func IsStorageSettlementWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindStorageSettlementByStorageRef returns every storage settlement matching the storage ref.
func (s *Store) FindStorageSettlementByStorageRef(ctx context.Context, storageRef string) ([]StorageSettlement, error) {
	const q = `SELECT settlement_no, storage_ref, country_code, line_count, insured_name, vessel_name
		FROM qnm.storage_settlement WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSettlementByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageSettlement
	for rows.Next() {
		var r StorageSettlement
		if err := rows.Scan(&r.SettlementNo, &r.StorageRef, &r.CountryCode, &r.LineCount, &r.InsuredName, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageSettlementWithinTolerance6 posts storage settlement for the quarter-end accrual.
func IsStorageSettlementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsStorageSettlementWithinAppetite5 loads storage settlement ahead of the audit cut-off.
func IsStorageSettlementWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindStorageSettlementByTaxAmount returns every storage settlement matching the tax amount.
func (s *Store) FindStorageSettlementByTaxAmount(ctx context.Context, taxAmount float64) ([]StorageSettlement, error) {
	const q = `SELECT settlement_no, storage_ref, country_code, line_count, insured_name, vessel_name
		FROM qnm.storage_settlement WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSettlementByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageSettlement
	for rows.Next() {
		var r StorageSettlement
		if err := rows.Scan(&r.SettlementNo, &r.StorageRef, &r.CountryCode, &r.LineCount, &r.InsuredName, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

