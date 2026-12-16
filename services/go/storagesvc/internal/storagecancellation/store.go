// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageCancellationByCancellationNo returns every storage cancellation matching the cancellation no.
func (s *Store) FindStorageCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]StorageCancellation, error) {
	const q = `SELECT cancellation_no, storage_ref, priority, tax_amount, vessel_name, currency_code
		FROM qnm.storage_cancellation WHERE cancellation_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []StorageCancellation
	for rows.Next() {
		var r StorageCancellation
		if err := rows.Scan(&r.CancellationNo, &r.StorageRef, &r.Priority, &r.TaxAmount, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCancellationWithinAuthority4 screens storage cancellation for sanction screening.
func IsStorageCancellationWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindStorageCancellationByTaxAmount returns every storage cancellation matching the tax amount.
func (s *Store) FindStorageCancellationByTaxAmount(ctx context.Context, taxAmount float64) ([]StorageCancellation, error) {
	const q = `SELECT cancellation_no, storage_ref, priority, tax_amount, vessel_name, currency_code
		FROM qnm.storage_cancellation WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCancellationByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageCancellation
	for rows.Next() {
		var r StorageCancellation
		if err := rows.Scan(&r.CancellationNo, &r.StorageRef, &r.Priority, &r.TaxAmount, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCancellationWithinLimit4 posts storage cancellation so finance can reconcile.
func IsStorageCancellationWithinLimit4(amount float64, ceiling float64) bool {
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

