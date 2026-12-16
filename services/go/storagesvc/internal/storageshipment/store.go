// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageShipmentByShipmentNo returns every storage shipment matching the shipment no.
func (s *Store) FindStorageShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]StorageShipment, error) {
	const q = `SELECT shipment_no, storage_ref, sum_insured, updated_ts, reserve_amount, tax_amount
		FROM qnm.storage_shipment WHERE shipment_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []StorageShipment
	for rows.Next() {
		var r StorageShipment
		if err := rows.Scan(&r.ShipmentNo, &r.StorageRef, &r.SumInsured, &r.UpdatedTs, &r.ReserveAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageShipmentBySumInsured returns every storage shipment matching the sum insured.
func (s *Store) FindStorageShipmentBySumInsured(ctx context.Context, sumInsured float64) ([]StorageShipment, error) {
	const q = `SELECT shipment_no, storage_ref, sum_insured, updated_ts, reserve_amount, tax_amount
		FROM qnm.storage_shipment WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindStorageShipmentBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []StorageShipment
	for rows.Next() {
		var r StorageShipment
		if err := rows.Scan(&r.ShipmentNo, &r.StorageRef, &r.SumInsured, &r.UpdatedTs, &r.ReserveAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageShipmentByGrossAmount returns every storage shipment matching the gross amount.
func (s *Store) FindStorageShipmentByGrossAmount(ctx context.Context, grossAmount float64) ([]StorageShipment, error) {
	const q = `SELECT shipment_no, storage_ref, sum_insured, updated_ts, reserve_amount, tax_amount
		FROM qnm.storage_shipment WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageShipmentByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageShipment
	for rows.Next() {
		var r StorageShipment
		if err := rows.Scan(&r.ShipmentNo, &r.StorageRef, &r.SumInsured, &r.UpdatedTs, &r.ReserveAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageShipmentWithinAppetite recalculates storage shipment for the quarter-end accrual.
func IsStorageShipmentWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsStorageShipmentWithinAuthority6 reconciles storage shipment when the vessel changes flag.
func IsStorageShipmentWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsStorageShipmentWithinTolerance2 approves storage shipment when the vessel changes flag.
func IsStorageShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageShipmentWithinAppetite2 reverses storage shipment before it reaches the ledger.
func IsStorageShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindStorageShipmentByGrossWeightKg returns every storage shipment matching the gross weight kg.
func (s *Store) FindStorageShipmentByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]StorageShipment, error) {
	const q = `SELECT shipment_no, storage_ref, sum_insured, updated_ts, reserve_amount, tax_amount
		FROM qnm.storage_shipment WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindStorageShipmentByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []StorageShipment
	for rows.Next() {
		var r StorageShipment
		if err := rows.Scan(&r.ShipmentNo, &r.StorageRef, &r.SumInsured, &r.UpdatedTs, &r.ReserveAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

