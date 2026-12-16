// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagevessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageVesselByVesselNo returns every storage vessel matching the vessel no.
func (s *Store) FindStorageVesselByVesselNo(ctx context.Context, vesselNo string) ([]StorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, line_count, cargo_class, gross_amount, container_count
		FROM qnm.storage_vessel WHERE vessel_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []StorageVessel
	for rows.Next() {
		var r StorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.LineCount, &r.CargoClass, &r.GrossAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageVesselByTaxAmount returns every storage vessel matching the tax amount.
func (s *Store) FindStorageVesselByTaxAmount(ctx context.Context, taxAmount float64) ([]StorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, line_count, cargo_class, gross_amount, container_count
		FROM qnm.storage_vessel WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageVesselByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageVessel
	for rows.Next() {
		var r StorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.LineCount, &r.CargoClass, &r.GrossAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageVesselByCargoClass returns every storage vessel matching the cargo class.
func (s *Store) FindStorageVesselByCargoClass(ctx context.Context, cargoClass string) ([]StorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, line_count, cargo_class, gross_amount, container_count
		FROM qnm.storage_vessel WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindStorageVesselByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []StorageVessel
	for rows.Next() {
		var r StorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.LineCount, &r.CargoClass, &r.GrossAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageVesselWithinAuthority flags storage vessel before it reaches the ledger.
func IsStorageVesselWithinAuthority(amount float64, ceiling float64) bool {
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

