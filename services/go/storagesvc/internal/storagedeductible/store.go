// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagedeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageDeductibleByDeductibleNo returns every storage deductible matching the deductible no.
func (s *Store) FindStorageDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]StorageDeductible, error) {
	const q = `SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount
		FROM qnm.storage_deductible WHERE deductible_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []StorageDeductible
	for rows.Next() {
		var r StorageDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.StorageRef, &r.CargoClass, &r.UpdatedTs, &r.LienFlag, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageDeductibleWithinAuthority2 enriches storage deductible for the quarter-end accrual.
func IsStorageDeductibleWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageDeductibleWithinTolerance3 flags storage deductible so finance can reconcile.
func IsStorageDeductibleWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStorageDeductibleWithinAuthority3 screens storage deductible for sanction screening.
func IsStorageDeductibleWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindStorageDeductibleByReserveAmount returns every storage deductible matching the reserve amount.
func (s *Store) FindStorageDeductibleByReserveAmount(ctx context.Context, reserveAmount float64) ([]StorageDeductible, error) {
	const q = `SELECT deductible_no, storage_ref, cargo_class, updated_ts, lien_flag, reserve_amount
		FROM qnm.storage_deductible WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageDeductibleByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageDeductible
	for rows.Next() {
		var r StorageDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.StorageRef, &r.CargoClass, &r.UpdatedTs, &r.LienFlag, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageDeductibleWithinTolerance4 approves storage deductible for sanction screening.
func IsStorageDeductibleWithinTolerance4(amount float64, ceiling float64) bool {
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

