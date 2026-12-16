// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageAccumulationByAccumulationNo returns every emea storage accumulation matching the accumulation no.
func (s *Store) FindEmeaStorageAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaStorageAccumulation, error) {
	const q = `SELECT accumulation_no, storage_ref, priority, tax_amount, reserve_amount, currency_code
		FROM qnm.emea_storage_accumulation WHERE accumulation_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAccumulation
	for rows.Next() {
		var r EmeaStorageAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.StorageRef, &r.Priority, &r.TaxAmount, &r.ReserveAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageAccumulationWithinAuthority3 recalculates emea storage accumulation before it reaches the ledger.
func IsEmeaStorageAccumulationWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageAccumulationByReserveAmount returns every emea storage accumulation matching the reserve amount.
func (s *Store) FindEmeaStorageAccumulationByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaStorageAccumulation, error) {
	const q = `SELECT accumulation_no, storage_ref, priority, tax_amount, reserve_amount, currency_code
		FROM qnm.emea_storage_accumulation WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAccumulationByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAccumulation
	for rows.Next() {
		var r EmeaStorageAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.StorageRef, &r.Priority, &r.TaxAmount, &r.ReserveAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageAccumulationWithinAuthority4 enriches emea storage accumulation for the monthly bordereau.
func IsEmeaStorageAccumulationWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

