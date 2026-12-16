// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerdocument

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea broker document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerDocumentByDocumentNo returns every emea broker document matching the document no.
func (s *Store) FindEmeaBrokerDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaBrokerDocument, error) {
	const q = `SELECT document_no, broker_ref, surveyor_ref, effective_date, gross_amount, lien_flag
		FROM qnm.emea_broker_document WHERE document_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerDocument
	for rows.Next() {
		var r EmeaBrokerDocument
		if err := rows.Scan(&r.DocumentNo, &r.BrokerRef, &r.SurveyorRef, &r.EffectiveDate, &r.GrossAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerDocumentByRatePct returns every emea broker document matching the rate pct.
func (s *Store) FindEmeaBrokerDocumentByRatePct(ctx context.Context, ratePct float64) ([]EmeaBrokerDocument, error) {
	const q = `SELECT document_no, broker_ref, surveyor_ref, effective_date, gross_amount, lien_flag
		FROM qnm.emea_broker_document WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerDocumentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerDocument
	for rows.Next() {
		var r EmeaBrokerDocument
		if err := rows.Scan(&r.DocumentNo, &r.BrokerRef, &r.SurveyorRef, &r.EffectiveDate, &r.GrossAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

