// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea storage endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageEndorsementByEndorsementNo returns every emea storage endorsement matching the endorsement no.
func (s *Store) FindEmeaStorageEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaStorageEndorsement, error) {
	const q = `SELECT endorsement_no, storage_ref, cargo_class, created_ts, voyage_ref, lien_flag
		FROM qnm.emea_storage_endorsement WHERE endorsement_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageEndorsement
	for rows.Next() {
		var r EmeaStorageEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.StorageRef, &r.CargoClass, &r.CreatedTs, &r.VoyageRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageEndorsementByTreatyRef returns every emea storage endorsement matching the treaty ref.
func (s *Store) FindEmeaStorageEndorsementByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaStorageEndorsement, error) {
	const q = `SELECT endorsement_no, storage_ref, cargo_class, created_ts, voyage_ref, lien_flag
		FROM qnm.emea_storage_endorsement WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageEndorsementByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageEndorsement
	for rows.Next() {
		var r EmeaStorageEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.StorageRef, &r.CargoClass, &r.CreatedTs, &r.VoyageRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageEndorsementByCreatedTs returns every emea storage endorsement matching the created ts.
func (s *Store) FindEmeaStorageEndorsementByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaStorageEndorsement, error) {
	const q = `SELECT endorsement_no, storage_ref, cargo_class, created_ts, voyage_ref, lien_flag
		FROM qnm.emea_storage_endorsement WHERE created_ts = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageEndorsementByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageEndorsement
	for rows.Next() {
		var r EmeaStorageEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.StorageRef, &r.CargoClass, &r.CreatedTs, &r.VoyageRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

