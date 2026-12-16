// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagerate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageRateByRateNo returns every storage rate matching the rate no.
func (s *Store) FindStorageRateByRateNo(ctx context.Context, rateNo string) ([]StorageRate, error) {
	const q = `SELECT rate_no, storage_ref, quantity, status_code, approved_flag, port_of_loading
		FROM qnm.storage_rate WHERE rate_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []StorageRate
	for rows.Next() {
		var r StorageRate
		if err := rows.Scan(&r.RateNo, &r.StorageRef, &r.Quantity, &r.StatusCode, &r.ApprovedFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageRateWithinTolerance3 loads storage rate once the treaty year rolls over.
func IsStorageRateWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindStorageRateByRateNo2 returns every storage rate matching the rate no.
func (s *Store) FindStorageRateByRateNo2(ctx context.Context, rateNo string) ([]StorageRate, error) {
	const q = `SELECT rate_no, storage_ref, quantity, status_code, approved_flag, port_of_loading
		FROM qnm.storage_rate WHERE rate_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRateByRateNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageRate
	for rows.Next() {
		var r StorageRate
		if err := rows.Scan(&r.RateNo, &r.StorageRef, &r.Quantity, &r.StatusCode, &r.ApprovedFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

