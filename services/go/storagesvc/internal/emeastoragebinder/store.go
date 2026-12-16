// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragebinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageBinderByBinderNo returns every emea storage binder matching the binder no.
func (s *Store) FindEmeaStorageBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaStorageBinder, error) {
	const q = `SELECT binder_no, storage_ref, voyage_ref, sum_insured, treaty_ref, approved_flag
		FROM qnm.emea_storage_binder WHERE binder_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageBinder
	for rows.Next() {
		var r EmeaStorageBinder
		if err := rows.Scan(&r.BinderNo, &r.StorageRef, &r.VoyageRef, &r.SumInsured, &r.TreatyRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageBinderByVesselName returns every emea storage binder matching the vessel name.
func (s *Store) FindEmeaStorageBinderByVesselName(ctx context.Context, vesselName string) ([]EmeaStorageBinder, error) {
	const q = `SELECT binder_no, storage_ref, voyage_ref, sum_insured, treaty_ref, approved_flag
		FROM qnm.emea_storage_binder WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageBinderByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageBinder
	for rows.Next() {
		var r EmeaStorageBinder
		if err := rows.Scan(&r.BinderNo, &r.StorageRef, &r.VoyageRef, &r.SumInsured, &r.TreatyRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageBinderWithinAuthority2 allocates emea storage binder for the claims handler queue.
func IsEmeaStorageBinderWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBinderWithinLimit2 allocates emea storage binder ahead of the audit cut-off.
func IsEmeaStorageBinderWithinLimit2(amount float64, ceiling float64) bool {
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

