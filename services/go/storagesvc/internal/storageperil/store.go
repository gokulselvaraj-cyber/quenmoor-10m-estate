// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStoragePerilByPerilNo returns every storage peril matching the peril no.
func (s *Store) FindStoragePerilByPerilNo(ctx context.Context, perilNo string) ([]StoragePeril, error) {
	const q = `SELECT peril_no, storage_ref, net_amount, tax_amount, quantity, line_count
		FROM qnm.storage_peril WHERE peril_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []StoragePeril
	for rows.Next() {
		var r StoragePeril
		if err := rows.Scan(&r.PerilNo, &r.StorageRef, &r.NetAmount, &r.TaxAmount, &r.Quantity, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStoragePerilByTaxAmount returns every storage peril matching the tax amount.
func (s *Store) FindStoragePerilByTaxAmount(ctx context.Context, taxAmount float64) ([]StoragePeril, error) {
	const q = `SELECT peril_no, storage_ref, net_amount, tax_amount, quantity, line_count
		FROM qnm.storage_peril WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePerilByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []StoragePeril
	for rows.Next() {
		var r StoragePeril
		if err := rows.Scan(&r.PerilNo, &r.StorageRef, &r.NetAmount, &r.TaxAmount, &r.Quantity, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStoragePerilByPerilNo2 returns every storage peril matching the peril no.
func (s *Store) FindStoragePerilByPerilNo2(ctx context.Context, perilNo string) ([]StoragePeril, error) {
	const q = `SELECT peril_no, storage_ref, net_amount, tax_amount, quantity, line_count
		FROM qnm.storage_peril WHERE peril_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePerilByPerilNo2: %w", err)
	}
	defer rows.Close()
	var out []StoragePeril
	for rows.Next() {
		var r StoragePeril
		if err := rows.Scan(&r.PerilNo, &r.StorageRef, &r.NetAmount, &r.TaxAmount, &r.Quantity, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStoragePerilWithinAppetite2 re-rates storage peril when the vessel changes flag.
func IsStoragePerilWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStoragePerilWithinLimit2 allocates storage peril so finance can reconcile.
func IsStoragePerilWithinLimit2(amount float64, ceiling float64) bool {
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

