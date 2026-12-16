// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstorageadjuster

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac storage adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageAdjusterByAdjusterNo returns every apac storage adjuster matching the adjuster no.
func (s *Store) FindApacStorageAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]ApacStorageAdjuster, error) {
	const q = `SELECT adjuster_no, storage_ref, priority, approved_flag, peril_code, treaty_ref
		FROM qnm.apac_storage_adjuster WHERE adjuster_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageAdjuster
	for rows.Next() {
		var r ApacStorageAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.StorageRef, &r.Priority, &r.ApprovedFlag, &r.PerilCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageAdjusterByApprovedFlag returns every apac storage adjuster matching the approved flag.
func (s *Store) FindApacStorageAdjusterByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacStorageAdjuster, error) {
	const q = `SELECT adjuster_no, storage_ref, priority, approved_flag, peril_code, treaty_ref
		FROM qnm.apac_storage_adjuster WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageAdjusterByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageAdjuster
	for rows.Next() {
		var r ApacStorageAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.StorageRef, &r.Priority, &r.ApprovedFlag, &r.PerilCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageAdjusterByRatePct returns every apac storage adjuster matching the rate pct.
func (s *Store) FindApacStorageAdjusterByRatePct(ctx context.Context, ratePct float64) ([]ApacStorageAdjuster, error) {
	const q = `SELECT adjuster_no, storage_ref, priority, approved_flag, peril_code, treaty_ref
		FROM qnm.apac_storage_adjuster WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageAdjusterByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageAdjuster
	for rows.Next() {
		var r ApacStorageAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.StorageRef, &r.Priority, &r.ApprovedFlag, &r.PerilCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageAdjusterByTaxAmount returns every apac storage adjuster matching the tax amount.
func (s *Store) FindApacStorageAdjusterByTaxAmount(ctx context.Context, taxAmount float64) ([]ApacStorageAdjuster, error) {
	const q = `SELECT adjuster_no, storage_ref, priority, approved_flag, peril_code, treaty_ref
		FROM qnm.apac_storage_adjuster WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageAdjusterByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageAdjuster
	for rows.Next() {
		var r ApacStorageAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.StorageRef, &r.Priority, &r.ApprovedFlag, &r.PerilCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

