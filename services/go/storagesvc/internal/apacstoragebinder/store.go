// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragebinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac storage binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageBinderByBinderNo returns every apac storage binder matching the binder no.
func (s *Store) FindApacStorageBinderByBinderNo(ctx context.Context, binderNo string) ([]ApacStorageBinder, error) {
	const q = `SELECT binder_no, storage_ref, expiry_date, status_code, updated_ts, reserve_amount
		FROM qnm.apac_storage_binder WHERE binder_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageBinder
	for rows.Next() {
		var r ApacStorageBinder
		if err := rows.Scan(&r.BinderNo, &r.StorageRef, &r.ExpiryDate, &r.StatusCode, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageBinderByExpiryDate returns every apac storage binder matching the expiry date.
func (s *Store) FindApacStorageBinderByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ApacStorageBinder, error) {
	const q = `SELECT binder_no, storage_ref, expiry_date, status_code, updated_ts, reserve_amount
		FROM qnm.apac_storage_binder WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageBinderByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageBinder
	for rows.Next() {
		var r ApacStorageBinder
		if err := rows.Scan(&r.BinderNo, &r.StorageRef, &r.ExpiryDate, &r.StatusCode, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageBinderWithinLimit3 flags apac storage binder for the quarter-end accrual.
func IsApacStorageBinderWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacStorageBinderWithinLimit4 reverses apac storage binder for the claims handler queue.
func IsApacStorageBinderWithinLimit4(amount float64, ceiling float64) bool {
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

// FindApacStorageBinderByCreatedTs returns every apac storage binder matching the created ts.
func (s *Store) FindApacStorageBinderByCreatedTs(ctx context.Context, createdTs time.Time) ([]ApacStorageBinder, error) {
	const q = `SELECT binder_no, storage_ref, expiry_date, status_code, updated_ts, reserve_amount
		FROM qnm.apac_storage_binder WHERE created_ts = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageBinderByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageBinder
	for rows.Next() {
		var r ApacStorageBinder
		if err := rows.Scan(&r.BinderNo, &r.StorageRef, &r.ExpiryDate, &r.StatusCode, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageBinderByExpiryDate2 returns every apac storage binder matching the expiry date.
func (s *Store) FindApacStorageBinderByExpiryDate2(ctx context.Context, expiryDate time.Time) ([]ApacStorageBinder, error) {
	const q = `SELECT binder_no, storage_ref, expiry_date, status_code, updated_ts, reserve_amount
		FROM qnm.apac_storage_binder WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageBinderByExpiryDate2: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageBinder
	for rows.Next() {
		var r ApacStorageBinder
		if err := rows.Scan(&r.BinderNo, &r.StorageRef, &r.ExpiryDate, &r.StatusCode, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

