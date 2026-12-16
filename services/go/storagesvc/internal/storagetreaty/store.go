// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagetreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageTreatyByTreatyNo returns every storage treaty matching the treaty no.
func (s *Store) FindStorageTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]StorageTreaty, error) {
	const q = `SELECT treaty_no, storage_ref, insured_name, priority, approved_flag, treaty_ref
		FROM qnm.storage_treaty WHERE treaty_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []StorageTreaty
	for rows.Next() {
		var r StorageTreaty
		if err := rows.Scan(&r.TreatyNo, &r.StorageRef, &r.InsuredName, &r.Priority, &r.ApprovedFlag, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageTreatyWithinTolerance5 posts storage treaty when the vessel changes flag.
func IsStorageTreatyWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindStorageTreatyByStorageRef returns every storage treaty matching the storage ref.
func (s *Store) FindStorageTreatyByStorageRef(ctx context.Context, storageRef string) ([]StorageTreaty, error) {
	const q = `SELECT treaty_no, storage_ref, insured_name, priority, approved_flag, treaty_ref
		FROM qnm.storage_treaty WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageTreatyByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageTreaty
	for rows.Next() {
		var r StorageTreaty
		if err := rows.Scan(&r.TreatyNo, &r.StorageRef, &r.InsuredName, &r.Priority, &r.ApprovedFlag, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageTreatyWithinTolerance6 re-rates storage treaty so finance can reconcile.
func IsStorageTreatyWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsStorageTreatyWithinAuthority5 reverses storage treaty for sanction screening.
func IsStorageTreatyWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsStorageTreatyWithinLimit validates storage treaty for the claims handler queue.
func IsStorageTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// FindStorageTreatyByPriority returns every storage treaty matching the priority.
func (s *Store) FindStorageTreatyByPriority(ctx context.Context, priority int) ([]StorageTreaty, error) {
	const q = `SELECT treaty_no, storage_ref, insured_name, priority, approved_flag, treaty_ref
		FROM qnm.storage_treaty WHERE priority = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindStorageTreatyByPriority: %w", err)
	}
	defer rows.Close()
	var out []StorageTreaty
	for rows.Next() {
		var r StorageTreaty
		if err := rows.Scan(&r.TreatyNo, &r.StorageRef, &r.InsuredName, &r.Priority, &r.ApprovedFlag, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

