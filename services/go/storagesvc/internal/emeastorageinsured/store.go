// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageinsured

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea storage insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageInsuredByInsuredNo returns every emea storage insured matching the insured no.
func (s *Store) FindEmeaStorageInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaStorageInsured, error) {
	const q = `SELECT insured_no, storage_ref, created_ts, voyage_ref, gross_amount, created_by
		FROM qnm.emea_storage_insured WHERE insured_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInsured
	for rows.Next() {
		var r EmeaStorageInsured
		if err := rows.Scan(&r.InsuredNo, &r.StorageRef, &r.CreatedTs, &r.VoyageRef, &r.GrossAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageInsuredByQuantity returns every emea storage insured matching the quantity.
func (s *Store) FindEmeaStorageInsuredByQuantity(ctx context.Context, quantity int) ([]EmeaStorageInsured, error) {
	const q = `SELECT insured_no, storage_ref, created_ts, voyage_ref, gross_amount, created_by
		FROM qnm.emea_storage_insured WHERE quantity = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInsuredByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInsured
	for rows.Next() {
		var r EmeaStorageInsured
		if err := rows.Scan(&r.InsuredNo, &r.StorageRef, &r.CreatedTs, &r.VoyageRef, &r.GrossAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

