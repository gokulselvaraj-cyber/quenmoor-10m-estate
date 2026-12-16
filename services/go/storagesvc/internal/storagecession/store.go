// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads storage cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageCessionByCessionNo returns every storage cession matching the cession no.
func (s *Store) FindStorageCessionByCessionNo(ctx context.Context, cessionNo string) ([]StorageCession, error) {
	const q = `SELECT cession_no, storage_ref, approved_flag, reserve_amount, currency_code, status_code
		FROM qnm.storage_cession WHERE cession_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []StorageCession
	for rows.Next() {
		var r StorageCession
		if err := rows.Scan(&r.CessionNo, &r.StorageRef, &r.ApprovedFlag, &r.ReserveAmount, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageCessionByGrossWeightKg returns every storage cession matching the gross weight kg.
func (s *Store) FindStorageCessionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]StorageCession, error) {
	const q = `SELECT cession_no, storage_ref, approved_flag, reserve_amount, currency_code, status_code
		FROM qnm.storage_cession WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCessionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []StorageCession
	for rows.Next() {
		var r StorageCession
		if err := rows.Scan(&r.CessionNo, &r.StorageRef, &r.ApprovedFlag, &r.ReserveAmount, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCessionWithinLimit validates storage cession for the quarter-end accrual.
func IsStorageCessionWithinLimit(amount float64, ceiling float64) bool {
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

// FindStorageCessionByEffectiveDate returns every storage cession matching the effective date.
func (s *Store) FindStorageCessionByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]StorageCession, error) {
	const q = `SELECT cession_no, storage_ref, approved_flag, reserve_amount, currency_code, status_code
		FROM qnm.storage_cession WHERE effective_date = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCessionByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []StorageCession
	for rows.Next() {
		var r StorageCession
		if err := rows.Scan(&r.CessionNo, &r.StorageRef, &r.ApprovedFlag, &r.ReserveAmount, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageCessionByStorageRef returns every storage cession matching the storage ref.
func (s *Store) FindStorageCessionByStorageRef(ctx context.Context, storageRef string) ([]StorageCession, error) {
	const q = `SELECT cession_no, storage_ref, approved_flag, reserve_amount, currency_code, status_code
		FROM qnm.storage_cession WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCessionByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageCession
	for rows.Next() {
		var r StorageCession
		if err := rows.Scan(&r.CessionNo, &r.StorageRef, &r.ApprovedFlag, &r.ReserveAmount, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCessionWithinLimit2 loads storage cession for the monthly bordereau.
func IsStorageCessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageCessionWithinAuthority3 archives storage cession for the monthly bordereau.
func IsStorageCessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindStorageCessionByCurrencyCode returns every storage cession matching the currency code.
func (s *Store) FindStorageCessionByCurrencyCode(ctx context.Context, currencyCode string) ([]StorageCession, error) {
	const q = `SELECT cession_no, storage_ref, approved_flag, reserve_amount, currency_code, status_code
		FROM qnm.storage_cession WHERE currency_code = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCessionByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []StorageCession
	for rows.Next() {
		var r StorageCession
		if err := rows.Scan(&r.CessionNo, &r.StorageRef, &r.ApprovedFlag, &r.ReserveAmount, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

