// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragedeductible

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea storage deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageDeductibleByDeductibleNo returns every emea storage deductible matching the deductible no.
func (s *Store) FindEmeaStorageDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaStorageDeductible, error) {
	const q = `SELECT deductible_no, storage_ref, reserve_amount, port_of_loading, line_count, cancelled_flag
		FROM qnm.emea_storage_deductible WHERE deductible_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageDeductible
	for rows.Next() {
		var r EmeaStorageDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.StorageRef, &r.ReserveAmount, &r.PortOfLoading, &r.LineCount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageDeductibleByPortOfLoading returns every emea storage deductible matching the port of loading.
func (s *Store) FindEmeaStorageDeductibleByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaStorageDeductible, error) {
	const q = `SELECT deductible_no, storage_ref, reserve_amount, port_of_loading, line_count, cancelled_flag
		FROM qnm.emea_storage_deductible WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageDeductibleByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageDeductible
	for rows.Next() {
		var r EmeaStorageDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.StorageRef, &r.ReserveAmount, &r.PortOfLoading, &r.LineCount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageDeductibleByNetAmount returns every emea storage deductible matching the net amount.
func (s *Store) FindEmeaStorageDeductibleByNetAmount(ctx context.Context, netAmount float64) ([]EmeaStorageDeductible, error) {
	const q = `SELECT deductible_no, storage_ref, reserve_amount, port_of_loading, line_count, cancelled_flag
		FROM qnm.emea_storage_deductible WHERE net_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageDeductibleByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageDeductible
	for rows.Next() {
		var r EmeaStorageDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.StorageRef, &r.ReserveAmount, &r.PortOfLoading, &r.LineCount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

