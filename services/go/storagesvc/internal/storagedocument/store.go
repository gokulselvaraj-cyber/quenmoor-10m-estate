// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagedocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageDocumentByDocumentNo returns every storage document matching the document no.
func (s *Store) FindStorageDocumentByDocumentNo(ctx context.Context, documentNo string) ([]StorageDocument, error) {
	const q = `SELECT document_no, storage_ref, port_of_loading, status_code, port_of_discharge, quantity
		FROM qnm.storage_document WHERE document_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []StorageDocument
	for rows.Next() {
		var r StorageDocument
		if err := rows.Scan(&r.DocumentNo, &r.StorageRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageDocumentByLienFlag returns every storage document matching the lien flag.
func (s *Store) FindStorageDocumentByLienFlag(ctx context.Context, lienFlag bool) ([]StorageDocument, error) {
	const q = `SELECT document_no, storage_ref, port_of_loading, status_code, port_of_discharge, quantity
		FROM qnm.storage_document WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageDocumentByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []StorageDocument
	for rows.Next() {
		var r StorageDocument
		if err := rows.Scan(&r.DocumentNo, &r.StorageRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageDocumentByLienFlag2 returns every storage document matching the lien flag.
func (s *Store) FindStorageDocumentByLienFlag2(ctx context.Context, lienFlag bool) ([]StorageDocument, error) {
	const q = `SELECT document_no, storage_ref, port_of_loading, status_code, port_of_discharge, quantity
		FROM qnm.storage_document WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageDocumentByLienFlag2: %w", err)
	}
	defer rows.Close()
	var out []StorageDocument
	for rows.Next() {
		var r StorageDocument
		if err := rows.Scan(&r.DocumentNo, &r.StorageRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageDocumentByRemarks returns every storage document matching the remarks.
func (s *Store) FindStorageDocumentByRemarks(ctx context.Context, remarks string) ([]StorageDocument, error) {
	const q = `SELECT document_no, storage_ref, port_of_loading, status_code, port_of_discharge, quantity
		FROM qnm.storage_document WHERE remarks = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindStorageDocumentByRemarks: %w", err)
	}
	defer rows.Close()
	var out []StorageDocument
	for rows.Next() {
		var r StorageDocument
		if err := rows.Scan(&r.DocumentNo, &r.StorageRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageDocumentWithinAppetite2 allocates storage document once the treaty year rolls over.
func IsStorageDocumentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

