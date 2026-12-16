// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstorageexposure

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac storage exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageExposureByExposureNo returns every apac storage exposure matching the exposure no.
func (s *Store) FindApacStorageExposureByExposureNo(ctx context.Context, exposureNo string) ([]ApacStorageExposure, error) {
	const q = `SELECT exposure_no, storage_ref, quantity, port_of_discharge, net_amount, priority
		FROM qnm.apac_storage_exposure WHERE exposure_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageExposure
	for rows.Next() {
		var r ApacStorageExposure
		if err := rows.Scan(&r.ExposureNo, &r.StorageRef, &r.Quantity, &r.PortOfDischarge, &r.NetAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageExposureByExposureNo2 returns every apac storage exposure matching the exposure no.
func (s *Store) FindApacStorageExposureByExposureNo2(ctx context.Context, exposureNo string) ([]ApacStorageExposure, error) {
	const q = `SELECT exposure_no, storage_ref, quantity, port_of_discharge, net_amount, priority
		FROM qnm.apac_storage_exposure WHERE exposure_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageExposureByExposureNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageExposure
	for rows.Next() {
		var r ApacStorageExposure
		if err := rows.Scan(&r.ExposureNo, &r.StorageRef, &r.Quantity, &r.PortOfDischarge, &r.NetAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageExposureByPortOfDischarge returns every apac storage exposure matching the port of discharge.
func (s *Store) FindApacStorageExposureByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacStorageExposure, error) {
	const q = `SELECT exposure_no, storage_ref, quantity, port_of_discharge, net_amount, priority
		FROM qnm.apac_storage_exposure WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageExposureByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageExposure
	for rows.Next() {
		var r ApacStorageExposure
		if err := rows.Scan(&r.ExposureNo, &r.StorageRef, &r.Quantity, &r.PortOfDischarge, &r.NetAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

