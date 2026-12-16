// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagehold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageHoldByHoldNo returns every storage hold matching the hold no.
func (s *Store) FindStorageHoldByHoldNo(ctx context.Context, holdNo string) ([]StorageHold, error) {
	const q = `SELECT hold_no, storage_ref, net_amount, contact_email, treaty_ref, approved_flag
		FROM qnm.storage_hold WHERE hold_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []StorageHold
	for rows.Next() {
		var r StorageHold
		if err := rows.Scan(&r.HoldNo, &r.StorageRef, &r.NetAmount, &r.ContactEmail, &r.TreatyRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageHoldByStorageRef returns every storage hold matching the storage ref.
func (s *Store) FindStorageHoldByStorageRef(ctx context.Context, storageRef string) ([]StorageHold, error) {
	const q = `SELECT hold_no, storage_ref, net_amount, contact_email, treaty_ref, approved_flag
		FROM qnm.storage_hold WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageHoldByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageHold
	for rows.Next() {
		var r StorageHold
		if err := rows.Scan(&r.HoldNo, &r.StorageRef, &r.NetAmount, &r.ContactEmail, &r.TreatyRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageHoldWithinAuthority3 extracts storage hold for the monthly bordereau.
func IsStorageHoldWithinAuthority3(amount float64, ceiling float64) bool {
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

