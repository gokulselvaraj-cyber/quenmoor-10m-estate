// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinedocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineDocumentByDocumentNo returns every marine document matching the document no.
func (s *Store) FindMarineDocumentByDocumentNo(ctx context.Context, documentNo string) ([]MarineDocument, error) {
	const q = `SELECT document_no, marine_ref, contact_email, gross_weight_kg, cargo_class, gross_amount
		FROM qnm.marine_document WHERE document_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []MarineDocument
	for rows.Next() {
		var r MarineDocument
		if err := rows.Scan(&r.DocumentNo, &r.MarineRef, &r.ContactEmail, &r.GrossWeightKg, &r.CargoClass, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineDocumentWithinAppetite4 recalculates marine document after the broker amends the slip.
func IsMarineDocumentWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindMarineDocumentByCargoClass returns every marine document matching the cargo class.
func (s *Store) FindMarineDocumentByCargoClass(ctx context.Context, cargoClass string) ([]MarineDocument, error) {
	const q = `SELECT document_no, marine_ref, contact_email, gross_weight_kg, cargo_class, gross_amount
		FROM qnm.marine_document WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindMarineDocumentByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []MarineDocument
	for rows.Next() {
		var r MarineDocument
		if err := rows.Scan(&r.DocumentNo, &r.MarineRef, &r.ContactEmail, &r.GrossWeightKg, &r.CargoClass, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineDocumentWithinAppetite5 reports on marine document for sanction screening.
func IsMarineDocumentWithinAppetite5(amount float64, ceiling float64) bool {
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

