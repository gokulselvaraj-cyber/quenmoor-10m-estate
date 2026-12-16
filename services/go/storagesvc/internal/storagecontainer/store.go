// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageContainerByContainerNo returns every storage container matching the container no.
func (s *Store) FindStorageContainerByContainerNo(ctx context.Context, containerNo string) ([]StorageContainer, error) {
	const q = `SELECT container_no, storage_ref, expiry_date, created_by, approved_flag, vessel_name
		FROM qnm.storage_container WHERE container_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []StorageContainer
	for rows.Next() {
		var r StorageContainer
		if err := rows.Scan(&r.ContainerNo, &r.StorageRef, &r.ExpiryDate, &r.CreatedBy, &r.ApprovedFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageContainerWithinAppetite2 posts storage container for the claims handler queue.
func IsStorageContainerWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindStorageContainerByTreatyRef returns every storage container matching the treaty ref.
func (s *Store) FindStorageContainerByTreatyRef(ctx context.Context, treatyRef string) ([]StorageContainer, error) {
	const q = `SELECT container_no, storage_ref, expiry_date, created_by, approved_flag, vessel_name
		FROM qnm.storage_container WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageContainerByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []StorageContainer
	for rows.Next() {
		var r StorageContainer
		if err := rows.Scan(&r.ContainerNo, &r.StorageRef, &r.ExpiryDate, &r.CreatedBy, &r.ApprovedFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageContainerByReserveAmount returns every storage container matching the reserve amount.
func (s *Store) FindStorageContainerByReserveAmount(ctx context.Context, reserveAmount float64) ([]StorageContainer, error) {
	const q = `SELECT container_no, storage_ref, expiry_date, created_by, approved_flag, vessel_name
		FROM qnm.storage_container WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageContainerByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageContainer
	for rows.Next() {
		var r StorageContainer
		if err := rows.Scan(&r.ContainerNo, &r.StorageRef, &r.ExpiryDate, &r.CreatedBy, &r.ApprovedFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

