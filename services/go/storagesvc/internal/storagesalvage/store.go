// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagesalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageSalvageBySalvageNo returns every storage salvage matching the salvage no.
func (s *Store) FindStorageSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]StorageSalvage, error) {
	const q = `SELECT salvage_no, storage_ref, cargo_class, deductible_amount, currency_code, surveyor_ref
		FROM qnm.storage_salvage WHERE salvage_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []StorageSalvage
	for rows.Next() {
		var r StorageSalvage
		if err := rows.Scan(&r.SalvageNo, &r.StorageRef, &r.CargoClass, &r.DeductibleAmount, &r.CurrencyCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageSalvageByCurrencyCode returns every storage salvage matching the currency code.
func (s *Store) FindStorageSalvageByCurrencyCode(ctx context.Context, currencyCode string) ([]StorageSalvage, error) {
	const q = `SELECT salvage_no, storage_ref, cargo_class, deductible_amount, currency_code, surveyor_ref
		FROM qnm.storage_salvage WHERE currency_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSalvageByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []StorageSalvage
	for rows.Next() {
		var r StorageSalvage
		if err := rows.Scan(&r.SalvageNo, &r.StorageRef, &r.CargoClass, &r.DeductibleAmount, &r.CurrencyCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageSalvageWithinTolerance allocates storage salvage when the vessel changes flag.
func IsStorageSalvageWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

