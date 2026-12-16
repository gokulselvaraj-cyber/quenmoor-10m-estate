// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragedocument

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea storage document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageDocumentByDocumentNo returns every emea storage document matching the document no.
func (s *Store) FindEmeaStorageDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaStorageDocument, error) {
	const q = `SELECT document_no, storage_ref, peril_code, rate_pct, line_count, sum_insured
		FROM qnm.emea_storage_document WHERE document_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageDocument
	for rows.Next() {
		var r EmeaStorageDocument
		if err := rows.Scan(&r.DocumentNo, &r.StorageRef, &r.PerilCode, &r.RatePct, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageDocumentByStatusCode returns every emea storage document matching the status code.
func (s *Store) FindEmeaStorageDocumentByStatusCode(ctx context.Context, statusCode string) ([]EmeaStorageDocument, error) {
	const q = `SELECT document_no, storage_ref, peril_code, rate_pct, line_count, sum_insured
		FROM qnm.emea_storage_document WHERE status_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageDocumentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageDocument
	for rows.Next() {
		var r EmeaStorageDocument
		if err := rows.Scan(&r.DocumentNo, &r.StorageRef, &r.PerilCode, &r.RatePct, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

