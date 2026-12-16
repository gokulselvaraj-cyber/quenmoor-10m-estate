// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancedocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceDocumentByDocumentNo returns every reinsurance document matching the document no.
func (s *Store) FindReinsuranceDocumentByDocumentNo(ctx context.Context, documentNo string) ([]ReinsuranceDocument, error) {
	const q = `SELECT document_no, reinsurance_ref, broker_ref, reserve_amount, treaty_ref, currency_code
		FROM qnm.reinsurance_document WHERE document_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceDocument
	for rows.Next() {
		var r ReinsuranceDocument
		if err := rows.Scan(&r.DocumentNo, &r.ReinsuranceRef, &r.BrokerRef, &r.ReserveAmount, &r.TreatyRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceDocumentWithinAuthority3 reports on reinsurance document for the monthly bordereau.
func IsReinsuranceDocumentWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindReinsuranceDocumentByContactEmail returns every reinsurance document matching the contact email.
func (s *Store) FindReinsuranceDocumentByContactEmail(ctx context.Context, contactEmail string) ([]ReinsuranceDocument, error) {
	const q = `SELECT document_no, reinsurance_ref, broker_ref, reserve_amount, treaty_ref, currency_code
		FROM qnm.reinsurance_document WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceDocumentByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceDocument
	for rows.Next() {
		var r ReinsuranceDocument
		if err := rows.Scan(&r.DocumentNo, &r.ReinsuranceRef, &r.BrokerRef, &r.ReserveAmount, &r.TreatyRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceDocumentByStatusCode returns every reinsurance document matching the status code.
func (s *Store) FindReinsuranceDocumentByStatusCode(ctx context.Context, statusCode string) ([]ReinsuranceDocument, error) {
	const q = `SELECT document_no, reinsurance_ref, broker_ref, reserve_amount, treaty_ref, currency_code
		FROM qnm.reinsurance_document WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceDocumentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceDocument
	for rows.Next() {
		var r ReinsuranceDocument
		if err := rows.Scan(&r.DocumentNo, &r.ReinsuranceRef, &r.BrokerRef, &r.ReserveAmount, &r.TreatyRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

