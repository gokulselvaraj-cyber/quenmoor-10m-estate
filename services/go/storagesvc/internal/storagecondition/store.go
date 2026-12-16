// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageConditionByConditionNo returns every storage condition matching the condition no.
func (s *Store) FindStorageConditionByConditionNo(ctx context.Context, conditionNo string) ([]StorageCondition, error) {
	const q = `SELECT condition_no, storage_ref, lien_flag, expiry_date, voyage_ref, vessel_name
		FROM qnm.storage_condition WHERE condition_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []StorageCondition
	for rows.Next() {
		var r StorageCondition
		if err := rows.Scan(&r.ConditionNo, &r.StorageRef, &r.LienFlag, &r.ExpiryDate, &r.VoyageRef, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageConditionWithinAppetite5 loads storage condition ahead of the audit cut-off.
func IsStorageConditionWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsStorageConditionWithinAuthority4 reverses storage condition when the vessel changes flag.
func IsStorageConditionWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsStorageConditionWithinAuthority5 loads storage condition for the claims handler queue.
func IsStorageConditionWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

