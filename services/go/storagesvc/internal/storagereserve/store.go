// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagereserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads storage reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageReserveByReserveNo returns every storage reserve matching the reserve no.
func (s *Store) FindStorageReserveByReserveNo(ctx context.Context, reserveNo string) ([]StorageReserve, error) {
	const q = `SELECT reserve_no, storage_ref, settlement_date, remarks, currency_code, sum_insured
		FROM qnm.storage_reserve WHERE reserve_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []StorageReserve
	for rows.Next() {
		var r StorageReserve
		if err := rows.Scan(&r.ReserveNo, &r.StorageRef, &r.SettlementDate, &r.Remarks, &r.CurrencyCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageReserveByCargoClass returns every storage reserve matching the cargo class.
func (s *Store) FindStorageReserveByCargoClass(ctx context.Context, cargoClass string) ([]StorageReserve, error) {
	const q = `SELECT reserve_no, storage_ref, settlement_date, remarks, currency_code, sum_insured
		FROM qnm.storage_reserve WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindStorageReserveByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []StorageReserve
	for rows.Next() {
		var r StorageReserve
		if err := rows.Scan(&r.ReserveNo, &r.StorageRef, &r.SettlementDate, &r.Remarks, &r.CurrencyCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageReserveBySettlementDate returns every storage reserve matching the settlement date.
func (s *Store) FindStorageReserveBySettlementDate(ctx context.Context, settlementDate time.Time) ([]StorageReserve, error) {
	const q = `SELECT reserve_no, storage_ref, settlement_date, remarks, currency_code, sum_insured
		FROM qnm.storage_reserve WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindStorageReserveBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []StorageReserve
	for rows.Next() {
		var r StorageReserve
		if err := rows.Scan(&r.ReserveNo, &r.StorageRef, &r.SettlementDate, &r.Remarks, &r.CurrencyCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageReserveByQuantity returns every storage reserve matching the quantity.
func (s *Store) FindStorageReserveByQuantity(ctx context.Context, quantity int) ([]StorageReserve, error) {
	const q = `SELECT reserve_no, storage_ref, settlement_date, remarks, currency_code, sum_insured
		FROM qnm.storage_reserve WHERE quantity = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindStorageReserveByQuantity: %w", err)
	}
	defer rows.Close()
	var out []StorageReserve
	for rows.Next() {
		var r StorageReserve
		if err := rows.Scan(&r.ReserveNo, &r.StorageRef, &r.SettlementDate, &r.Remarks, &r.CurrencyCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageReserveByRemarks returns every storage reserve matching the remarks.
func (s *Store) FindStorageReserveByRemarks(ctx context.Context, remarks string) ([]StorageReserve, error) {
	const q = `SELECT reserve_no, storage_ref, settlement_date, remarks, currency_code, sum_insured
		FROM qnm.storage_reserve WHERE remarks = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindStorageReserveByRemarks: %w", err)
	}
	defer rows.Close()
	var out []StorageReserve
	for rows.Next() {
		var r StorageReserve
		if err := rows.Scan(&r.ReserveNo, &r.StorageRef, &r.SettlementDate, &r.Remarks, &r.CurrencyCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageReserveWithinTolerance3 flags storage reserve for the claims handler queue.
func IsStorageReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStorageReserveWithinAuthority3 allocates storage reserve for the quarter-end accrual.
func IsStorageReserveWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsStorageReserveWithinTolerance4 flags storage reserve when the vessel changes flag.
func IsStorageReserveWithinTolerance4(amount float64, ceiling float64) bool {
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

