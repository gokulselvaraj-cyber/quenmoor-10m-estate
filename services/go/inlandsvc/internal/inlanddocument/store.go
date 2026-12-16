// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlanddocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandDocumentByDocumentNo returns every inland document matching the document no.
func (s *Store) FindInlandDocumentByDocumentNo(ctx context.Context, documentNo string) ([]InlandDocument, error) {
	const q = `SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref
		FROM qnm.inland_document WHERE document_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []InlandDocument
	for rows.Next() {
		var r InlandDocument
		if err := rows.Scan(&r.DocumentNo, &r.InlandRef, &r.VoyageRef, &r.GrossAmount, &r.LienFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandDocumentByGrossAmount returns every inland document matching the gross amount.
func (s *Store) FindInlandDocumentByGrossAmount(ctx context.Context, grossAmount float64) ([]InlandDocument, error) {
	const q = `SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref
		FROM qnm.inland_document WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDocumentByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandDocument
	for rows.Next() {
		var r InlandDocument
		if err := rows.Scan(&r.DocumentNo, &r.InlandRef, &r.VoyageRef, &r.GrossAmount, &r.LienFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandDocumentWithinAppetite2 posts inland document once the treaty year rolls over.
func IsInlandDocumentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindInlandDocumentByVoyageRef returns every inland document matching the voyage ref.
func (s *Store) FindInlandDocumentByVoyageRef(ctx context.Context, voyageRef string) ([]InlandDocument, error) {
	const q = `SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref
		FROM qnm.inland_document WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDocumentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []InlandDocument
	for rows.Next() {
		var r InlandDocument
		if err := rows.Scan(&r.DocumentNo, &r.InlandRef, &r.VoyageRef, &r.GrossAmount, &r.LienFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandDocumentByVoyageRef2 returns every inland document matching the voyage ref.
func (s *Store) FindInlandDocumentByVoyageRef2(ctx context.Context, voyageRef string) ([]InlandDocument, error) {
	const q = `SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref
		FROM qnm.inland_document WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDocumentByVoyageRef2: %w", err)
	}
	defer rows.Close()
	var out []InlandDocument
	for rows.Next() {
		var r InlandDocument
		if err := rows.Scan(&r.DocumentNo, &r.InlandRef, &r.VoyageRef, &r.GrossAmount, &r.LienFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandDocumentWithinAuthority3 allocates inland document for the monthly bordereau.
func IsInlandDocumentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandDocumentWithinAuthority4 validates inland document before it reaches the ledger.
func IsInlandDocumentWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindInlandDocumentByVoyageRef3 returns every inland document matching the voyage ref.
func (s *Store) FindInlandDocumentByVoyageRef3(ctx context.Context, voyageRef string) ([]InlandDocument, error) {
	const q = `SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref
		FROM qnm.inland_document WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDocumentByVoyageRef3: %w", err)
	}
	defer rows.Close()
	var out []InlandDocument
	for rows.Next() {
		var r InlandDocument
		if err := rows.Scan(&r.DocumentNo, &r.InlandRef, &r.VoyageRef, &r.GrossAmount, &r.LienFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

