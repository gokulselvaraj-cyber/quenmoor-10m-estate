// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea storage adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageAdjusterByAdjusterNo returns every emea storage adjuster matching the adjuster no.
func (s *Store) FindEmeaStorageAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaStorageAdjuster, error) {
	const q = `SELECT adjuster_no, storage_ref, settlement_date, expiry_date, vessel_name, line_count
		FROM qnm.emea_storage_adjuster WHERE adjuster_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAdjuster
	for rows.Next() {
		var r EmeaStorageAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.StorageRef, &r.SettlementDate, &r.ExpiryDate, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageAdjusterByEffectiveDate returns every emea storage adjuster matching the effective date.
func (s *Store) FindEmeaStorageAdjusterByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaStorageAdjuster, error) {
	const q = `SELECT adjuster_no, storage_ref, settlement_date, expiry_date, vessel_name, line_count
		FROM qnm.emea_storage_adjuster WHERE effective_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAdjusterByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAdjuster
	for rows.Next() {
		var r EmeaStorageAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.StorageRef, &r.SettlementDate, &r.ExpiryDate, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

