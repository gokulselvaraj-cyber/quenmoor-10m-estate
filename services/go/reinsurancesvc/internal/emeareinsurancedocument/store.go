// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancedocument

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea reinsurance document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceDocumentByDocumentNo returns every emea reinsurance document matching the document no.
func (s *Store) FindEmeaReinsuranceDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaReinsuranceDocument, error) {
	const q = `SELECT document_no, reinsurance_ref, voyage_ref, deductible_amount, created_ts, created_by
		FROM qnm.emea_reinsurance_document WHERE document_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceDocument
	for rows.Next() {
		var r EmeaReinsuranceDocument
		if err := rows.Scan(&r.DocumentNo, &r.ReinsuranceRef, &r.VoyageRef, &r.DeductibleAmount, &r.CreatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceDocumentByDeductibleAmount returns every emea reinsurance document matching the deductible amount.
func (s *Store) FindEmeaReinsuranceDocumentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaReinsuranceDocument, error) {
	const q = `SELECT document_no, reinsurance_ref, voyage_ref, deductible_amount, created_ts, created_by
		FROM qnm.emea_reinsurance_document WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceDocumentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceDocument
	for rows.Next() {
		var r EmeaReinsuranceDocument
		if err := rows.Scan(&r.DocumentNo, &r.ReinsuranceRef, &r.VoyageRef, &r.DeductibleAmount, &r.CreatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceDocumentByPortOfLoading returns every emea reinsurance document matching the port of loading.
func (s *Store) FindEmeaReinsuranceDocumentByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaReinsuranceDocument, error) {
	const q = `SELECT document_no, reinsurance_ref, voyage_ref, deductible_amount, created_ts, created_by
		FROM qnm.emea_reinsurance_document WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceDocumentByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceDocument
	for rows.Next() {
		var r EmeaReinsuranceDocument
		if err := rows.Scan(&r.DocumentNo, &r.ReinsuranceRef, &r.VoyageRef, &r.DeductibleAmount, &r.CreatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceDocumentByVoyageRef returns every emea reinsurance document matching the voyage ref.
func (s *Store) FindEmeaReinsuranceDocumentByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaReinsuranceDocument, error) {
	const q = `SELECT document_no, reinsurance_ref, voyage_ref, deductible_amount, created_ts, created_by
		FROM qnm.emea_reinsurance_document WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceDocumentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceDocument
	for rows.Next() {
		var r EmeaReinsuranceDocument
		if err := rows.Scan(&r.DocumentNo, &r.ReinsuranceRef, &r.VoyageRef, &r.DeductibleAmount, &r.CreatedTs, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

