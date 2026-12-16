// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragevoyage

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea storage voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageVoyageByVoyageNo returns every emea storage voyage matching the voyage no.
func (s *Store) FindEmeaStorageVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaStorageVoyage, error) {
	const q = `SELECT voyage_no, storage_ref, updated_ts, country_code, vessel_name, container_count
		FROM qnm.emea_storage_voyage WHERE voyage_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageVoyage
	for rows.Next() {
		var r EmeaStorageVoyage
		if err := rows.Scan(&r.VoyageNo, &r.StorageRef, &r.UpdatedTs, &r.CountryCode, &r.VesselName, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageVoyageByCreatedTs returns every emea storage voyage matching the created ts.
func (s *Store) FindEmeaStorageVoyageByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaStorageVoyage, error) {
	const q = `SELECT voyage_no, storage_ref, updated_ts, country_code, vessel_name, container_count
		FROM qnm.emea_storage_voyage WHERE created_ts = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageVoyageByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageVoyage
	for rows.Next() {
		var r EmeaStorageVoyage
		if err := rows.Scan(&r.VoyageNo, &r.StorageRef, &r.UpdatedTs, &r.CountryCode, &r.VesselName, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

