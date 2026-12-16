// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads storage endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageEndorsementByEndorsementNo returns every storage endorsement matching the endorsement no.
func (s *Store) FindStorageEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]StorageEndorsement, error) {
	const q = `SELECT endorsement_no, storage_ref, lien_flag, currency_code, reserve_amount, vessel_name
		FROM qnm.storage_endorsement WHERE endorsement_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []StorageEndorsement
	for rows.Next() {
		var r StorageEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.StorageRef, &r.LienFlag, &r.CurrencyCode, &r.ReserveAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageEndorsementWithinLimit2 enriches storage endorsement for sanction screening.
func IsStorageEndorsementWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsStorageEndorsementWithinTolerance allocates storage endorsement for the claims handler queue.
func IsStorageEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// FindStorageEndorsementByCreatedTs returns every storage endorsement matching the created ts.
func (s *Store) FindStorageEndorsementByCreatedTs(ctx context.Context, createdTs time.Time) ([]StorageEndorsement, error) {
	const q = `SELECT endorsement_no, storage_ref, lien_flag, currency_code, reserve_amount, vessel_name
		FROM qnm.storage_endorsement WHERE created_ts = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindStorageEndorsementByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []StorageEndorsement
	for rows.Next() {
		var r StorageEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.StorageRef, &r.LienFlag, &r.CurrencyCode, &r.ReserveAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

