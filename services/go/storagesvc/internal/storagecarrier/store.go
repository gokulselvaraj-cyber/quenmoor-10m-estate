// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageCarrierByCarrierNo returns every storage carrier matching the carrier no.
func (s *Store) FindStorageCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]StorageCarrier, error) {
	const q = `SELECT carrier_no, storage_ref, created_ts, broker_ref, insured_name, reserve_amount
		FROM qnm.storage_carrier WHERE carrier_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []StorageCarrier
	for rows.Next() {
		var r StorageCarrier
		if err := rows.Scan(&r.CarrierNo, &r.StorageRef, &r.CreatedTs, &r.BrokerRef, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCarrierWithinTolerance3 reconciles storage carrier after the broker amends the slip.
func IsStorageCarrierWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindStorageCarrierByStorageRef returns every storage carrier matching the storage ref.
func (s *Store) FindStorageCarrierByStorageRef(ctx context.Context, storageRef string) ([]StorageCarrier, error) {
	const q = `SELECT carrier_no, storage_ref, created_ts, broker_ref, insured_name, reserve_amount
		FROM qnm.storage_carrier WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCarrierByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageCarrier
	for rows.Next() {
		var r StorageCarrier
		if err := rows.Scan(&r.CarrierNo, &r.StorageRef, &r.CreatedTs, &r.BrokerRef, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCarrierWithinTolerance4 screens storage carrier before it reaches the ledger.
func IsStorageCarrierWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsStorageCarrierWithinAppetite reports on storage carrier for the nightly close.
func IsStorageCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageCarrierWithinAuthority allocates storage carrier for the quarter-end accrual.
func IsStorageCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageCarrierWithinLimit allocates storage carrier for the nightly close.
func IsStorageCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// FindStorageCarrierByTreatyRef returns every storage carrier matching the treaty ref.
func (s *Store) FindStorageCarrierByTreatyRef(ctx context.Context, treatyRef string) ([]StorageCarrier, error) {
	const q = `SELECT carrier_no, storage_ref, created_ts, broker_ref, insured_name, reserve_amount
		FROM qnm.storage_carrier WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCarrierByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []StorageCarrier
	for rows.Next() {
		var r StorageCarrier
		if err := rows.Scan(&r.CarrierNo, &r.StorageRef, &r.CreatedTs, &r.BrokerRef, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

