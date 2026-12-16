// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectdocument

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea project document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectDocumentByDocumentNo returns every emea project document matching the document no.
func (s *Store) FindEmeaProjectDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaProjectDocument, error) {
	const q = `SELECT document_no, project_ref, surveyor_ref, net_amount, expiry_date, cancelled_flag
		FROM qnm.emea_project_document WHERE document_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectDocument
	for rows.Next() {
		var r EmeaProjectDocument
		if err := rows.Scan(&r.DocumentNo, &r.ProjectRef, &r.SurveyorRef, &r.NetAmount, &r.ExpiryDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectDocumentByBrokerRef returns every emea project document matching the broker ref.
func (s *Store) FindEmeaProjectDocumentByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaProjectDocument, error) {
	const q = `SELECT document_no, project_ref, surveyor_ref, net_amount, expiry_date, cancelled_flag
		FROM qnm.emea_project_document WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectDocumentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectDocument
	for rows.Next() {
		var r EmeaProjectDocument
		if err := rows.Scan(&r.DocumentNo, &r.ProjectRef, &r.SurveyorRef, &r.NetAmount, &r.ExpiryDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

