// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectdocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectDocumentByDocumentNo returns every project document matching the document no.
func (s *Store) FindProjectDocumentByDocumentNo(ctx context.Context, documentNo string) ([]ProjectDocument, error) {
	const q = `SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge
		FROM qnm.project_document WHERE document_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectDocument
	for rows.Next() {
		var r ProjectDocument
		if err := rows.Scan(&r.DocumentNo, &r.ProjectRef, &r.UpdatedTs, &r.SumInsured, &r.CreatedBy, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectDocumentByBrokerRef returns every project document matching the broker ref.
func (s *Store) FindProjectDocumentByBrokerRef(ctx context.Context, brokerRef string) ([]ProjectDocument, error) {
	const q = `SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge
		FROM qnm.project_document WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDocumentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectDocument
	for rows.Next() {
		var r ProjectDocument
		if err := rows.Scan(&r.DocumentNo, &r.ProjectRef, &r.UpdatedTs, &r.SumInsured, &r.CreatedBy, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectDocumentByNetAmount returns every project document matching the net amount.
func (s *Store) FindProjectDocumentByNetAmount(ctx context.Context, netAmount float64) ([]ProjectDocument, error) {
	const q = `SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge
		FROM qnm.project_document WHERE net_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDocumentByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectDocument
	for rows.Next() {
		var r ProjectDocument
		if err := rows.Scan(&r.DocumentNo, &r.ProjectRef, &r.UpdatedTs, &r.SumInsured, &r.CreatedBy, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectDocumentWithinAppetite2 reconciles project document when the vessel changes flag.
func IsProjectDocumentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindProjectDocumentByCancelledFlag returns every project document matching the cancelled flag.
func (s *Store) FindProjectDocumentByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ProjectDocument, error) {
	const q = `SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge
		FROM qnm.project_document WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDocumentByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectDocument
	for rows.Next() {
		var r ProjectDocument
		if err := rows.Scan(&r.DocumentNo, &r.ProjectRef, &r.UpdatedTs, &r.SumInsured, &r.CreatedBy, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectDocumentByCreatedBy returns every project document matching the created by.
func (s *Store) FindProjectDocumentByCreatedBy(ctx context.Context, createdBy string) ([]ProjectDocument, error) {
	const q = `SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge
		FROM qnm.project_document WHERE created_by = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDocumentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ProjectDocument
	for rows.Next() {
		var r ProjectDocument
		if err := rows.Scan(&r.DocumentNo, &r.ProjectRef, &r.UpdatedTs, &r.SumInsured, &r.CreatedBy, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectDocumentByProjectRef returns every project document matching the project ref.
func (s *Store) FindProjectDocumentByProjectRef(ctx context.Context, projectRef string) ([]ProjectDocument, error) {
	const q = `SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge
		FROM qnm.project_document WHERE project_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDocumentByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectDocument
	for rows.Next() {
		var r ProjectDocument
		if err := rows.Scan(&r.DocumentNo, &r.ProjectRef, &r.UpdatedTs, &r.SumInsured, &r.CreatedBy, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

