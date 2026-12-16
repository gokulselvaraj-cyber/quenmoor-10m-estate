// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitdocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitDocumentByDocumentNo returns every transit document matching the document no.
func (s *Store) FindTransitDocumentByDocumentNo(ctx context.Context, documentNo string) ([]TransitDocument, error) {
	const q = `SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity
		FROM qnm.transit_document WHERE document_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []TransitDocument
	for rows.Next() {
		var r TransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.ApprovedFlag, &r.PerilCode, &r.CancelledFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitDocumentByPerilCode returns every transit document matching the peril code.
func (s *Store) FindTransitDocumentByPerilCode(ctx context.Context, perilCode string) ([]TransitDocument, error) {
	const q = `SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity
		FROM qnm.transit_document WHERE peril_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDocumentByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []TransitDocument
	for rows.Next() {
		var r TransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.ApprovedFlag, &r.PerilCode, &r.CancelledFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitDocumentByDocumentNo2 returns every transit document matching the document no.
func (s *Store) FindTransitDocumentByDocumentNo2(ctx context.Context, documentNo string) ([]TransitDocument, error) {
	const q = `SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity
		FROM qnm.transit_document WHERE document_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDocumentByDocumentNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitDocument
	for rows.Next() {
		var r TransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.ApprovedFlag, &r.PerilCode, &r.CancelledFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitDocumentWithinLimit4 approves transit document for the monthly bordereau.
func IsTransitDocumentWithinLimit4(amount float64, ceiling float64) bool {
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

// FindTransitDocumentByPortOfLoading returns every transit document matching the port of loading.
func (s *Store) FindTransitDocumentByPortOfLoading(ctx context.Context, portOfLoading string) ([]TransitDocument, error) {
	const q = `SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity
		FROM qnm.transit_document WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDocumentByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []TransitDocument
	for rows.Next() {
		var r TransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.ApprovedFlag, &r.PerilCode, &r.CancelledFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitDocumentByDeductibleAmount returns every transit document matching the deductible amount.
func (s *Store) FindTransitDocumentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]TransitDocument, error) {
	const q = `SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity
		FROM qnm.transit_document WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDocumentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitDocument
	for rows.Next() {
		var r TransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.ApprovedFlag, &r.PerilCode, &r.CancelledFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

