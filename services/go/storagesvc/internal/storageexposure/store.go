// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageexposure

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads storage exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageExposureByExposureNo returns every storage exposure matching the exposure no.
func (s *Store) FindStorageExposureByExposureNo(ctx context.Context, exposureNo string) ([]StorageExposure, error) {
	const q = `SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority
		FROM qnm.storage_exposure WHERE exposure_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []StorageExposure
	for rows.Next() {
		var r StorageExposure
		if err := rows.Scan(&r.ExposureNo, &r.StorageRef, &r.PortOfLoading, &r.VesselName, &r.ContactEmail, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageExposureByExposureNo2 returns every storage exposure matching the exposure no.
func (s *Store) FindStorageExposureByExposureNo2(ctx context.Context, exposureNo string) ([]StorageExposure, error) {
	const q = `SELECT exposure_no, storage_ref, port_of_loading, vessel_name, contact_email, priority
		FROM qnm.storage_exposure WHERE exposure_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageExposureByExposureNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageExposure
	for rows.Next() {
		var r StorageExposure
		if err := rows.Scan(&r.ExposureNo, &r.StorageRef, &r.PortOfLoading, &r.VesselName, &r.ContactEmail, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

