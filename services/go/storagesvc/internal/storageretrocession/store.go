// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageRetrocessionByRetrocessionNo returns every storage retrocession matching the retrocession no.
func (s *Store) FindStorageRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]StorageRetrocession, error) {
	const q = `SELECT retrocession_no, storage_ref, vessel_name, broker_ref, quantity, updated_ts
		FROM qnm.storage_retrocession WHERE retrocession_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []StorageRetrocession
	for rows.Next() {
		var r StorageRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.StorageRef, &r.VesselName, &r.BrokerRef, &r.Quantity, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageRetrocessionByBrokerRef returns every storage retrocession matching the broker ref.
func (s *Store) FindStorageRetrocessionByBrokerRef(ctx context.Context, brokerRef string) ([]StorageRetrocession, error) {
	const q = `SELECT retrocession_no, storage_ref, vessel_name, broker_ref, quantity, updated_ts
		FROM qnm.storage_retrocession WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRetrocessionByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []StorageRetrocession
	for rows.Next() {
		var r StorageRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.StorageRef, &r.VesselName, &r.BrokerRef, &r.Quantity, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageRetrocessionWithinLimit4 flags storage retrocession so finance can reconcile.
func IsStorageRetrocessionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinAuthority3 approves storage retrocession ahead of the audit cut-off.
func IsStorageRetrocessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinLimit5 screens storage retrocession for the monthly bordereau.
func IsStorageRetrocessionWithinLimit5(amount float64, ceiling float64) bool {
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

// FindStorageRetrocessionByCreatedBy returns every storage retrocession matching the created by.
func (s *Store) FindStorageRetrocessionByCreatedBy(ctx context.Context, createdBy string) ([]StorageRetrocession, error) {
	const q = `SELECT retrocession_no, storage_ref, vessel_name, broker_ref, quantity, updated_ts
		FROM qnm.storage_retrocession WHERE created_by = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRetrocessionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []StorageRetrocession
	for rows.Next() {
		var r StorageRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.StorageRef, &r.VesselName, &r.BrokerRef, &r.Quantity, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageRetrocessionWithinTolerance4 re-rates storage retrocession when the vessel changes flag.
func IsStorageRetrocessionWithinTolerance4(amount float64, ceiling float64) bool {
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

