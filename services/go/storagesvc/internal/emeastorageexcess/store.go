// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageExcessByExcessNo returns every emea storage excess matching the excess no.
func (s *Store) FindEmeaStorageExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaStorageExcess, error) {
	const q = `SELECT excess_no, storage_ref, updated_ts, currency_code, sum_insured, cargo_class
		FROM qnm.emea_storage_excess WHERE excess_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExcess
	for rows.Next() {
		var r EmeaStorageExcess
		if err := rows.Scan(&r.ExcessNo, &r.StorageRef, &r.UpdatedTs, &r.CurrencyCode, &r.SumInsured, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageExcessByStorageRef returns every emea storage excess matching the storage ref.
func (s *Store) FindEmeaStorageExcessByStorageRef(ctx context.Context, storageRef string) ([]EmeaStorageExcess, error) {
	const q = `SELECT excess_no, storage_ref, updated_ts, currency_code, sum_insured, cargo_class
		FROM qnm.emea_storage_excess WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExcessByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExcess
	for rows.Next() {
		var r EmeaStorageExcess
		if err := rows.Scan(&r.ExcessNo, &r.StorageRef, &r.UpdatedTs, &r.CurrencyCode, &r.SumInsured, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageExcessWithinAuthority enriches emea storage excess for the quarter-end accrual.
func IsEmeaStorageExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExcessWithinAppetite2 re-rates emea storage excess for the quarter-end accrual.
func IsEmeaStorageExcessWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageExcessBySumInsured returns every emea storage excess matching the sum insured.
func (s *Store) FindEmeaStorageExcessBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaStorageExcess, error) {
	const q = `SELECT excess_no, storage_ref, updated_ts, currency_code, sum_insured, cargo_class
		FROM qnm.emea_storage_excess WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExcessBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExcess
	for rows.Next() {
		var r EmeaStorageExcess
		if err := rows.Scan(&r.ExcessNo, &r.StorageRef, &r.UpdatedTs, &r.CurrencyCode, &r.SumInsured, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageExcessByExpiryDate returns every emea storage excess matching the expiry date.
func (s *Store) FindEmeaStorageExcessByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaStorageExcess, error) {
	const q = `SELECT excess_no, storage_ref, updated_ts, currency_code, sum_insured, cargo_class
		FROM qnm.emea_storage_excess WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExcessByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExcess
	for rows.Next() {
		var r EmeaStorageExcess
		if err := rows.Scan(&r.ExcessNo, &r.StorageRef, &r.UpdatedTs, &r.CurrencyCode, &r.SumInsured, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageExcessWithinTolerance4 validates emea storage excess for the nightly close.
func IsEmeaStorageExcessWithinTolerance4(amount float64, ceiling float64) bool {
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

