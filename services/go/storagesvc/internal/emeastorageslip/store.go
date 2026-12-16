// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageSlipBySlipNo returns every emea storage slip matching the slip no.
func (s *Store) FindEmeaStorageSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaStorageSlip, error) {
	const q = `SELECT slip_no, storage_ref, reserve_amount, cargo_class, cancelled_flag, vessel_name
		FROM qnm.emea_storage_slip WHERE slip_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSlip
	for rows.Next() {
		var r EmeaStorageSlip
		if err := rows.Scan(&r.SlipNo, &r.StorageRef, &r.ReserveAmount, &r.CargoClass, &r.CancelledFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageSlipByCargoClass returns every emea storage slip matching the cargo class.
func (s *Store) FindEmeaStorageSlipByCargoClass(ctx context.Context, cargoClass string) ([]EmeaStorageSlip, error) {
	const q = `SELECT slip_no, storage_ref, reserve_amount, cargo_class, cancelled_flag, vessel_name
		FROM qnm.emea_storage_slip WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSlipByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSlip
	for rows.Next() {
		var r EmeaStorageSlip
		if err := rows.Scan(&r.SlipNo, &r.StorageRef, &r.ReserveAmount, &r.CargoClass, &r.CancelledFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageSlipBySlipNo2 returns every emea storage slip matching the slip no.
func (s *Store) FindEmeaStorageSlipBySlipNo2(ctx context.Context, slipNo string) ([]EmeaStorageSlip, error) {
	const q = `SELECT slip_no, storage_ref, reserve_amount, cargo_class, cancelled_flag, vessel_name
		FROM qnm.emea_storage_slip WHERE slip_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageSlipBySlipNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageSlip
	for rows.Next() {
		var r EmeaStorageSlip
		if err := rows.Scan(&r.SlipNo, &r.StorageRef, &r.ReserveAmount, &r.CargoClass, &r.CancelledFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageSlipWithinAppetite2 recalculates emea storage slip ahead of the audit cut-off.
func IsEmeaStorageSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

