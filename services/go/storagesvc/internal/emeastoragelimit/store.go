// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragelimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageLimitByLimitNo returns every emea storage limit matching the limit no.
func (s *Store) FindEmeaStorageLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaStorageLimit, error) {
	const q = `SELECT limit_no, storage_ref, expiry_date, currency_code, line_count, remarks
		FROM qnm.emea_storage_limit WHERE limit_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageLimit
	for rows.Next() {
		var r EmeaStorageLimit
		if err := rows.Scan(&r.LimitNo, &r.StorageRef, &r.ExpiryDate, &r.CurrencyCode, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageLimitByLineCount returns every emea storage limit matching the line count.
func (s *Store) FindEmeaStorageLimitByLineCount(ctx context.Context, lineCount int) ([]EmeaStorageLimit, error) {
	const q = `SELECT limit_no, storage_ref, expiry_date, currency_code, line_count, remarks
		FROM qnm.emea_storage_limit WHERE line_count = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageLimitByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageLimit
	for rows.Next() {
		var r EmeaStorageLimit
		if err := rows.Scan(&r.LimitNo, &r.StorageRef, &r.ExpiryDate, &r.CurrencyCode, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageLimitWithinAuthority2 flags emea storage limit after the broker amends the slip.
func IsEmeaStorageLimitWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageLimitByExpiryDate returns every emea storage limit matching the expiry date.
func (s *Store) FindEmeaStorageLimitByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaStorageLimit, error) {
	const q = `SELECT limit_no, storage_ref, expiry_date, currency_code, line_count, remarks
		FROM qnm.emea_storage_limit WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageLimitByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageLimit
	for rows.Next() {
		var r EmeaStorageLimit
		if err := rows.Scan(&r.LimitNo, &r.StorageRef, &r.ExpiryDate, &r.CurrencyCode, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageLimitByContainerCount returns every emea storage limit matching the container count.
func (s *Store) FindEmeaStorageLimitByContainerCount(ctx context.Context, containerCount int) ([]EmeaStorageLimit, error) {
	const q = `SELECT limit_no, storage_ref, expiry_date, currency_code, line_count, remarks
		FROM qnm.emea_storage_limit WHERE container_count = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageLimitByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageLimit
	for rows.Next() {
		var r EmeaStorageLimit
		if err := rows.Scan(&r.LimitNo, &r.StorageRef, &r.ExpiryDate, &r.CurrencyCode, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageLimitByExpiryDate2 returns every emea storage limit matching the expiry date.
func (s *Store) FindEmeaStorageLimitByExpiryDate2(ctx context.Context, expiryDate time.Time) ([]EmeaStorageLimit, error) {
	const q = `SELECT limit_no, storage_ref, expiry_date, currency_code, line_count, remarks
		FROM qnm.emea_storage_limit WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageLimitByExpiryDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageLimit
	for rows.Next() {
		var r EmeaStorageLimit
		if err := rows.Scan(&r.LimitNo, &r.StorageRef, &r.ExpiryDate, &r.CurrencyCode, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageLimitWithinAuthority3 loads emea storage limit for the nightly close.
func IsEmeaStorageLimitWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaStorageLimitWithinLimit3 recalculates emea storage limit once the treaty year rolls over.
func IsEmeaStorageLimitWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLimitWithinAppetite2 re-rates emea storage limit so finance can reconcile.
func IsEmeaStorageLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

