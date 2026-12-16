// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageAdjusterByAdjusterNo returns every storage adjuster matching the adjuster no.
func (s *Store) FindStorageAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]StorageAdjuster, error) {
	const q = `SELECT adjuster_no, storage_ref, port_of_loading, lien_flag, cargo_class, rate_pct
		FROM qnm.storage_adjuster WHERE adjuster_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []StorageAdjuster
	for rows.Next() {
		var r StorageAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.StorageRef, &r.PortOfLoading, &r.LienFlag, &r.CargoClass, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageAdjusterWithinLimit3 validates storage adjuster before it reaches the ledger.
func IsStorageAdjusterWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsStorageAdjusterWithinAppetite6 recalculates storage adjuster for sanction screening.
func IsStorageAdjusterWithinAppetite6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindStorageAdjusterByAdjusterNo2 returns every storage adjuster matching the adjuster no.
func (s *Store) FindStorageAdjusterByAdjusterNo2(ctx context.Context, adjusterNo string) ([]StorageAdjuster, error) {
	const q = `SELECT adjuster_no, storage_ref, port_of_loading, lien_flag, cargo_class, rate_pct
		FROM qnm.storage_adjuster WHERE adjuster_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAdjusterByAdjusterNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageAdjuster
	for rows.Next() {
		var r StorageAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.StorageRef, &r.PortOfLoading, &r.LienFlag, &r.CargoClass, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

