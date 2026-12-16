// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarinedocument

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac marine document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineDocumentByDocumentNo returns every apac marine document matching the document no.
func (s *Store) FindApacMarineDocumentByDocumentNo(ctx context.Context, documentNo string) ([]ApacMarineDocument, error) {
	const q = `SELECT document_no, marine_ref, remarks, net_amount, expiry_date, tax_amount
		FROM qnm.apac_marine_document WHERE document_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineDocument
	for rows.Next() {
		var r ApacMarineDocument
		if err := rows.Scan(&r.DocumentNo, &r.MarineRef, &r.Remarks, &r.NetAmount, &r.ExpiryDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineDocumentByNetAmount returns every apac marine document matching the net amount.
func (s *Store) FindApacMarineDocumentByNetAmount(ctx context.Context, netAmount float64) ([]ApacMarineDocument, error) {
	const q = `SELECT document_no, marine_ref, remarks, net_amount, expiry_date, tax_amount
		FROM qnm.apac_marine_document WHERE net_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineDocumentByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineDocument
	for rows.Next() {
		var r ApacMarineDocument
		if err := rows.Scan(&r.DocumentNo, &r.MarineRef, &r.Remarks, &r.NetAmount, &r.ExpiryDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

