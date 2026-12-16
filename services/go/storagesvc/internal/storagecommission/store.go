// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecommission

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads storage commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageCommissionByCommissionNo returns every storage commission matching the commission no.
func (s *Store) FindStorageCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]StorageCommission, error) {
	const q = `SELECT commission_no, storage_ref, created_ts, status_code, quantity, vessel_name
		FROM qnm.storage_commission WHERE commission_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []StorageCommission
	for rows.Next() {
		var r StorageCommission
		if err := rows.Scan(&r.CommissionNo, &r.StorageRef, &r.CreatedTs, &r.StatusCode, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageCommissionByContainerCount returns every storage commission matching the container count.
func (s *Store) FindStorageCommissionByContainerCount(ctx context.Context, containerCount int) ([]StorageCommission, error) {
	const q = `SELECT commission_no, storage_ref, created_ts, status_code, quantity, vessel_name
		FROM qnm.storage_commission WHERE container_count = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCommissionByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []StorageCommission
	for rows.Next() {
		var r StorageCommission
		if err := rows.Scan(&r.CommissionNo, &r.StorageRef, &r.CreatedTs, &r.StatusCode, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageCommissionByCommissionNo2 returns every storage commission matching the commission no.
func (s *Store) FindStorageCommissionByCommissionNo2(ctx context.Context, commissionNo string) ([]StorageCommission, error) {
	const q = `SELECT commission_no, storage_ref, created_ts, status_code, quantity, vessel_name
		FROM qnm.storage_commission WHERE commission_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCommissionByCommissionNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageCommission
	for rows.Next() {
		var r StorageCommission
		if err := rows.Scan(&r.CommissionNo, &r.StorageRef, &r.CreatedTs, &r.StatusCode, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

