// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinedocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineDocumentByDocumentNo returns every emea marine document matching the document no.
func (s *Store) FindEmeaMarineDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaMarineDocument, error) {
	const q = `SELECT document_no, marine_ref, updated_ts, lien_flag, cargo_class, quantity
		FROM qnm.emea_marine_document WHERE document_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDocument
	for rows.Next() {
		var r EmeaMarineDocument
		if err := rows.Scan(&r.DocumentNo, &r.MarineRef, &r.UpdatedTs, &r.LienFlag, &r.CargoClass, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineDocumentByApprovedFlag returns every emea marine document matching the approved flag.
func (s *Store) FindEmeaMarineDocumentByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaMarineDocument, error) {
	const q = `SELECT document_no, marine_ref, updated_ts, lien_flag, cargo_class, quantity
		FROM qnm.emea_marine_document WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDocumentByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDocument
	for rows.Next() {
		var r EmeaMarineDocument
		if err := rows.Scan(&r.DocumentNo, &r.MarineRef, &r.UpdatedTs, &r.LienFlag, &r.CargoClass, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineDocumentWithinAuthority4 archives emea marine document after the broker amends the slip.
func IsEmeaMarineDocumentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineDocumentWithinLimit approves emea marine document once the treaty year rolls over.
func IsEmeaMarineDocumentWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaMarineDocumentByInsuredName returns every emea marine document matching the insured name.
func (s *Store) FindEmeaMarineDocumentByInsuredName(ctx context.Context, insuredName string) ([]EmeaMarineDocument, error) {
	const q = `SELECT document_no, marine_ref, updated_ts, lien_flag, cargo_class, quantity
		FROM qnm.emea_marine_document WHERE insured_name = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDocumentByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDocument
	for rows.Next() {
		var r EmeaMarineDocument
		if err := rows.Scan(&r.DocumentNo, &r.MarineRef, &r.UpdatedTs, &r.LienFlag, &r.CargoClass, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineDocumentWithinTolerance5 archives emea marine document for the monthly bordereau.
func IsEmeaMarineDocumentWithinTolerance5(amount float64, ceiling float64) bool {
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

