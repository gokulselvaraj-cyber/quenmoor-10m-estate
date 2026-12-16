// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlanddocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandDocumentByDocumentNo returns every emea inland document matching the document no.
func (s *Store) FindEmeaInlandDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaInlandDocument, error) {
	const q = `SELECT document_no, inland_ref, deductible_amount, reserve_amount, expiry_date, gross_amount
		FROM qnm.emea_inland_document WHERE document_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDocument
	for rows.Next() {
		var r EmeaInlandDocument
		if err := rows.Scan(&r.DocumentNo, &r.InlandRef, &r.DeductibleAmount, &r.ReserveAmount, &r.ExpiryDate, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandDocumentByPortOfDischarge returns every emea inland document matching the port of discharge.
func (s *Store) FindEmeaInlandDocumentByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaInlandDocument, error) {
	const q = `SELECT document_no, inland_ref, deductible_amount, reserve_amount, expiry_date, gross_amount
		FROM qnm.emea_inland_document WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDocumentByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDocument
	for rows.Next() {
		var r EmeaInlandDocument
		if err := rows.Scan(&r.DocumentNo, &r.InlandRef, &r.DeductibleAmount, &r.ReserveAmount, &r.ExpiryDate, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandDocumentWithinTolerance3 archives emea inland document for the monthly bordereau.
func IsEmeaInlandDocumentWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaInlandDocumentByExpiryDate returns every emea inland document matching the expiry date.
func (s *Store) FindEmeaInlandDocumentByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaInlandDocument, error) {
	const q = `SELECT document_no, inland_ref, deductible_amount, reserve_amount, expiry_date, gross_amount
		FROM qnm.emea_inland_document WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDocumentByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDocument
	for rows.Next() {
		var r EmeaInlandDocument
		if err := rows.Scan(&r.DocumentNo, &r.InlandRef, &r.DeductibleAmount, &r.ReserveAmount, &r.ExpiryDate, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandDocumentWithinAuthority5 allocates emea inland document for the claims handler queue.
func IsEmeaInlandDocumentWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaInlandDocumentByVoyageRef returns every emea inland document matching the voyage ref.
func (s *Store) FindEmeaInlandDocumentByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaInlandDocument, error) {
	const q = `SELECT document_no, inland_ref, deductible_amount, reserve_amount, expiry_date, gross_amount
		FROM qnm.emea_inland_document WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDocumentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDocument
	for rows.Next() {
		var r EmeaInlandDocument
		if err := rows.Scan(&r.DocumentNo, &r.InlandRef, &r.DeductibleAmount, &r.ReserveAmount, &r.ExpiryDate, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

