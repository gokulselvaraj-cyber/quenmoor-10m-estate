// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargodocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoDocumentByDocumentNo returns every cargo document matching the document no.
func (s *Store) FindCargoDocumentByDocumentNo(ctx context.Context, documentNo string) ([]CargoDocument, error) {
	const q = `SELECT document_no, cargo_ref, voyage_ref, created_by, currency_code, contact_email
		FROM qnm.cargo_document WHERE document_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []CargoDocument
	for rows.Next() {
		var r CargoDocument
		if err := rows.Scan(&r.DocumentNo, &r.CargoRef, &r.VoyageRef, &r.CreatedBy, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoDocumentByNetAmount returns every cargo document matching the net amount.
func (s *Store) FindCargoDocumentByNetAmount(ctx context.Context, netAmount float64) ([]CargoDocument, error) {
	const q = `SELECT document_no, cargo_ref, voyage_ref, created_by, currency_code, contact_email
		FROM qnm.cargo_document WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDocumentByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoDocument
	for rows.Next() {
		var r CargoDocument
		if err := rows.Scan(&r.DocumentNo, &r.CargoRef, &r.VoyageRef, &r.CreatedBy, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoDocumentByGrossAmount returns every cargo document matching the gross amount.
func (s *Store) FindCargoDocumentByGrossAmount(ctx context.Context, grossAmount float64) ([]CargoDocument, error) {
	const q = `SELECT document_no, cargo_ref, voyage_ref, created_by, currency_code, contact_email
		FROM qnm.cargo_document WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDocumentByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoDocument
	for rows.Next() {
		var r CargoDocument
		if err := rows.Scan(&r.DocumentNo, &r.CargoRef, &r.VoyageRef, &r.CreatedBy, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoDocumentWithinAppetite2 validates cargo document for the quarter-end accrual.
func IsCargoDocumentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

