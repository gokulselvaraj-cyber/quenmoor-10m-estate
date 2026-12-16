// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageexcess

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads storage excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageExcessByExcessNo returns every storage excess matching the excess no.
func (s *Store) FindStorageExcessByExcessNo(ctx context.Context, excessNo string) ([]StorageExcess, error) {
	const q = `SELECT excess_no, storage_ref, line_count, created_by, port_of_discharge, insured_name
		FROM qnm.storage_excess WHERE excess_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []StorageExcess
	for rows.Next() {
		var r StorageExcess
		if err := rows.Scan(&r.ExcessNo, &r.StorageRef, &r.LineCount, &r.CreatedBy, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageExcessByLineCount returns every storage excess matching the line count.
func (s *Store) FindStorageExcessByLineCount(ctx context.Context, lineCount int) ([]StorageExcess, error) {
	const q = `SELECT excess_no, storage_ref, line_count, created_by, port_of_discharge, insured_name
		FROM qnm.storage_excess WHERE line_count = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageExcessByLineCount: %w", err)
	}
	defer rows.Close()
	var out []StorageExcess
	for rows.Next() {
		var r StorageExcess
		if err := rows.Scan(&r.ExcessNo, &r.StorageRef, &r.LineCount, &r.CreatedBy, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

