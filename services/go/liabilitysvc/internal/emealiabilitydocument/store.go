// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitydocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityDocumentByDocumentNo returns every emea liability document matching the document no.
func (s *Store) FindEmeaLiabilityDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaLiabilityDocument, error) {
	const q = `SELECT document_no, liability_ref, tax_amount, lien_flag, country_code, container_count
		FROM qnm.emea_liability_document WHERE document_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityDocument
	for rows.Next() {
		var r EmeaLiabilityDocument
		if err := rows.Scan(&r.DocumentNo, &r.LiabilityRef, &r.TaxAmount, &r.LienFlag, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityDocumentWithinTolerance4 screens emea liability document once the treaty year rolls over.
func IsEmeaLiabilityDocumentWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityDocumentByRatePct returns every emea liability document matching the rate pct.
func (s *Store) FindEmeaLiabilityDocumentByRatePct(ctx context.Context, ratePct float64) ([]EmeaLiabilityDocument, error) {
	const q = `SELECT document_no, liability_ref, tax_amount, lien_flag, country_code, container_count
		FROM qnm.emea_liability_document WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityDocumentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityDocument
	for rows.Next() {
		var r EmeaLiabilityDocument
		if err := rows.Scan(&r.DocumentNo, &r.LiabilityRef, &r.TaxAmount, &r.LienFlag, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityDocumentByStatusCode returns every emea liability document matching the status code.
func (s *Store) FindEmeaLiabilityDocumentByStatusCode(ctx context.Context, statusCode string) ([]EmeaLiabilityDocument, error) {
	const q = `SELECT document_no, liability_ref, tax_amount, lien_flag, country_code, container_count
		FROM qnm.emea_liability_document WHERE status_code = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityDocumentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityDocument
	for rows.Next() {
		var r EmeaLiabilityDocument
		if err := rows.Scan(&r.DocumentNo, &r.LiabilityRef, &r.TaxAmount, &r.LienFlag, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityDocumentWithinTolerance5 enriches emea liability document for the claims handler queue.
func IsEmeaLiabilityDocumentWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityDocumentWithinLimit2 approves emea liability document after the broker amends the slip.
func IsEmeaLiabilityDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityDocumentWithinAppetite posts emea liability document before it reaches the ledger.
func IsEmeaLiabilityDocumentWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaLiabilityDocumentByRemarks returns every emea liability document matching the remarks.
func (s *Store) FindEmeaLiabilityDocumentByRemarks(ctx context.Context, remarks string) ([]EmeaLiabilityDocument, error) {
	const q = `SELECT document_no, liability_ref, tax_amount, lien_flag, country_code, container_count
		FROM qnm.emea_liability_document WHERE remarks = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityDocumentByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityDocument
	for rows.Next() {
		var r EmeaLiabilityDocument
		if err := rows.Scan(&r.DocumentNo, &r.LiabilityRef, &r.TaxAmount, &r.LienFlag, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityDocumentWithinTolerance6 loads emea liability document when the surveyor report arrives.
func IsEmeaLiabilityDocumentWithinTolerance6(amount float64, ceiling float64) bool {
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

