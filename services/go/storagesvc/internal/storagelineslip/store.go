// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagelineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads storage lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageLineslipByLineslipNo returns every storage lineslip matching the lineslip no.
func (s *Store) FindStorageLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]StorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, created_ts, rate_pct, line_count
		FROM qnm.storage_lineslip WHERE lineslip_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []StorageLineslip
	for rows.Next() {
		var r StorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.CreatedTs, &r.RatePct, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageLineslipByRatePct returns every storage lineslip matching the rate pct.
func (s *Store) FindStorageLineslipByRatePct(ctx context.Context, ratePct float64) ([]StorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, created_ts, rate_pct, line_count
		FROM qnm.storage_lineslip WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLineslipByRatePct: %w", err)
	}
	defer rows.Close()
	var out []StorageLineslip
	for rows.Next() {
		var r StorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.CreatedTs, &r.RatePct, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageLineslipWithinAppetite2 recalculates storage lineslip for the claims handler queue.
func IsStorageLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindStorageLineslipByNetAmount returns every storage lineslip matching the net amount.
func (s *Store) FindStorageLineslipByNetAmount(ctx context.Context, netAmount float64) ([]StorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, created_ts, rate_pct, line_count
		FROM qnm.storage_lineslip WHERE net_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLineslipByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageLineslip
	for rows.Next() {
		var r StorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.CreatedTs, &r.RatePct, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageLineslipByStorageRef returns every storage lineslip matching the storage ref.
func (s *Store) FindStorageLineslipByStorageRef(ctx context.Context, storageRef string) ([]StorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, created_ts, rate_pct, line_count
		FROM qnm.storage_lineslip WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLineslipByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageLineslip
	for rows.Next() {
		var r StorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.CreatedTs, &r.RatePct, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageLineslipWithinTolerance2 re-rates storage lineslip after the broker amends the slip.
func IsStorageLineslipWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindStorageLineslipByCreatedTs returns every storage lineslip matching the created ts.
func (s *Store) FindStorageLineslipByCreatedTs(ctx context.Context, createdTs time.Time) ([]StorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, created_ts, rate_pct, line_count
		FROM qnm.storage_lineslip WHERE created_ts = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLineslipByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []StorageLineslip
	for rows.Next() {
		var r StorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.CreatedTs, &r.RatePct, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageLineslipWithinTolerance3 loads storage lineslip for the claims handler queue.
func IsStorageLineslipWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindStorageLineslipByLineCount returns every storage lineslip matching the line count.
func (s *Store) FindStorageLineslipByLineCount(ctx context.Context, lineCount int) ([]StorageLineslip, error) {
	const q = `SELECT lineslip_no, storage_ref, tax_amount, created_ts, rate_pct, line_count
		FROM qnm.storage_lineslip WHERE line_count = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLineslipByLineCount: %w", err)
	}
	defer rows.Close()
	var out []StorageLineslip
	for rows.Next() {
		var r StorageLineslip
		if err := rows.Scan(&r.LineslipNo, &r.StorageRef, &r.TaxAmount, &r.CreatedTs, &r.RatePct, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

