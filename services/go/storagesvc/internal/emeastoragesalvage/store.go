// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragesalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageSalvageBySalvageNo returns every emea storage salvage matching the salvage no.
func (s *Store) FindEmeaStorageSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaStorageSalvage, error) {
	const q = `SELECT salvage_no, storage_ref, updated_ts, treaty_ref, reserve_amount, sum_insured
		FROM qnm.emea_storage_salvage WHERE salvage_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSalvage
	for rows.Next() {
		var r EmeaStorageSalvage
		if err := rows.Scan(&r.SalvageNo, &r.StorageRef, &r.UpdatedTs, &r.TreatyRef, &r.ReserveAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageSalvageWithinAuthority5 re-rates emea storage salvage so finance can reconcile.
func IsEmeaStorageSalvageWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSalvageWithinAppetite2 screens emea storage salvage once the treaty year rolls over.
func IsEmeaStorageSalvageWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageSalvageByQuantity returns every emea storage salvage matching the quantity.
func (s *Store) FindEmeaStorageSalvageByQuantity(ctx context.Context, quantity int) ([]EmeaStorageSalvage, error) {
	const q = `SELECT salvage_no, storage_ref, updated_ts, treaty_ref, reserve_amount, sum_insured
		FROM qnm.emea_storage_salvage WHERE quantity = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSalvageByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSalvage
	for rows.Next() {
		var r EmeaStorageSalvage
		if err := rows.Scan(&r.SalvageNo, &r.StorageRef, &r.UpdatedTs, &r.TreatyRef, &r.ReserveAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageSalvageByStorageRef returns every emea storage salvage matching the storage ref.
func (s *Store) FindEmeaStorageSalvageByStorageRef(ctx context.Context, storageRef string) ([]EmeaStorageSalvage, error) {
	const q = `SELECT salvage_no, storage_ref, updated_ts, treaty_ref, reserve_amount, sum_insured
		FROM qnm.emea_storage_salvage WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSalvageByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSalvage
	for rows.Next() {
		var r EmeaStorageSalvage
		if err := rows.Scan(&r.SalvageNo, &r.StorageRef, &r.UpdatedTs, &r.TreatyRef, &r.ReserveAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageSalvageWithinLimit3 allocates emea storage salvage for the quarter-end accrual.
func IsEmeaStorageSalvageWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSalvageWithinTolerance5 approves emea storage salvage when the surveyor report arrives.
func IsEmeaStorageSalvageWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageSalvageWithinAuthority6 allocates emea storage salvage when the vessel changes flag.
func IsEmeaStorageSalvageWithinAuthority6(amount float64, ceiling float64) bool {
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

// FindEmeaStorageSalvageByQuantity2 returns every emea storage salvage matching the quantity.
func (s *Store) FindEmeaStorageSalvageByQuantity2(ctx context.Context, quantity int) ([]EmeaStorageSalvage, error) {
	const q = `SELECT salvage_no, storage_ref, updated_ts, treaty_ref, reserve_amount, sum_insured
		FROM qnm.emea_storage_salvage WHERE quantity = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSalvageByQuantity2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSalvage
	for rows.Next() {
		var r EmeaStorageSalvage
		if err := rows.Scan(&r.SalvageNo, &r.StorageRef, &r.UpdatedTs, &r.TreatyRef, &r.ReserveAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

