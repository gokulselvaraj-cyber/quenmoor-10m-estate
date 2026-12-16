// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagelimit

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads storage limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageLimitByLimitNo returns every storage limit matching the limit no.
func (s *Store) FindStorageLimitByLimitNo(ctx context.Context, limitNo string) ([]StorageLimit, error) {
	const q = `SELECT limit_no, storage_ref, sum_insured, rate_pct, contact_email, approved_flag
		FROM qnm.storage_limit WHERE limit_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []StorageLimit
	for rows.Next() {
		var r StorageLimit
		if err := rows.Scan(&r.LimitNo, &r.StorageRef, &r.SumInsured, &r.RatePct, &r.ContactEmail, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageLimitByPortOfLoading returns every storage limit matching the port of loading.
func (s *Store) FindStorageLimitByPortOfLoading(ctx context.Context, portOfLoading string) ([]StorageLimit, error) {
	const q = `SELECT limit_no, storage_ref, sum_insured, rate_pct, contact_email, approved_flag
		FROM qnm.storage_limit WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLimitByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []StorageLimit
	for rows.Next() {
		var r StorageLimit
		if err := rows.Scan(&r.LimitNo, &r.StorageRef, &r.SumInsured, &r.RatePct, &r.ContactEmail, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageLimitByLimitNo2 returns every storage limit matching the limit no.
func (s *Store) FindStorageLimitByLimitNo2(ctx context.Context, limitNo string) ([]StorageLimit, error) {
	const q = `SELECT limit_no, storage_ref, sum_insured, rate_pct, contact_email, approved_flag
		FROM qnm.storage_limit WHERE limit_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageLimitByLimitNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageLimit
	for rows.Next() {
		var r StorageLimit
		if err := rows.Scan(&r.LimitNo, &r.StorageRef, &r.SumInsured, &r.RatePct, &r.ContactEmail, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

