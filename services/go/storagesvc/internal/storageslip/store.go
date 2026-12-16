// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageSlipBySlipNo returns every storage slip matching the slip no.
func (s *Store) FindStorageSlipBySlipNo(ctx context.Context, slipNo string) ([]StorageSlip, error) {
	const q = `SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg
		FROM qnm.storage_slip WHERE slip_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []StorageSlip
	for rows.Next() {
		var r StorageSlip
		if err := rows.Scan(&r.SlipNo, &r.StorageRef, &r.ReserveAmount, &r.UpdatedTs, &r.LienFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageSlipWithinAuthority recalculates storage slip ahead of the audit cut-off.
func IsStorageSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageSlipWithinAppetite3 loads storage slip for the nightly close.
func IsStorageSlipWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindStorageSlipByLienFlag returns every storage slip matching the lien flag.
func (s *Store) FindStorageSlipByLienFlag(ctx context.Context, lienFlag bool) ([]StorageSlip, error) {
	const q = `SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg
		FROM qnm.storage_slip WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSlipByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []StorageSlip
	for rows.Next() {
		var r StorageSlip
		if err := rows.Scan(&r.SlipNo, &r.StorageRef, &r.ReserveAmount, &r.UpdatedTs, &r.LienFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageSlipBySlipNo2 returns every storage slip matching the slip no.
func (s *Store) FindStorageSlipBySlipNo2(ctx context.Context, slipNo string) ([]StorageSlip, error) {
	const q = `SELECT slip_no, storage_ref, reserve_amount, updated_ts, lien_flag, gross_weight_kg
		FROM qnm.storage_slip WHERE slip_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageSlipBySlipNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageSlip
	for rows.Next() {
		var r StorageSlip
		if err := rows.Scan(&r.SlipNo, &r.StorageRef, &r.ReserveAmount, &r.UpdatedTs, &r.LienFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageSlipWithinTolerance flags storage slip once the treaty year rolls over.
func IsStorageSlipWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

