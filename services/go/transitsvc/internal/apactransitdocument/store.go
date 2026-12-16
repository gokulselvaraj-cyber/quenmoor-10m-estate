// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitdocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac transit document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitDocumentByDocumentNo returns every apac transit document matching the document no.
func (s *Store) FindApacTransitDocumentByDocumentNo(ctx context.Context, documentNo string) ([]ApacTransitDocument, error) {
	const q = `SELECT document_no, transit_ref, expiry_date, lien_flag, sum_insured, created_by
		FROM qnm.apac_transit_document WHERE document_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitDocument
	for rows.Next() {
		var r ApacTransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.ExpiryDate, &r.LienFlag, &r.SumInsured, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitDocumentWithinAuthority3 screens apac transit document when the vessel changes flag.
func IsApacTransitDocumentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacTransitDocumentWithinTolerance4 loads apac transit document ahead of the audit cut-off.
func IsApacTransitDocumentWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindApacTransitDocumentBySumInsured returns every apac transit document matching the sum insured.
func (s *Store) FindApacTransitDocumentBySumInsured(ctx context.Context, sumInsured float64) ([]ApacTransitDocument, error) {
	const q = `SELECT document_no, transit_ref, expiry_date, lien_flag, sum_insured, created_by
		FROM qnm.apac_transit_document WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitDocumentBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitDocument
	for rows.Next() {
		var r ApacTransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.ExpiryDate, &r.LienFlag, &r.SumInsured, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitDocumentWithinTolerance5 recalculates apac transit document for the claims handler queue.
func IsApacTransitDocumentWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacTransitDocumentWithinLimit3 loads apac transit document once the treaty year rolls over.
func IsApacTransitDocumentWithinLimit3(amount float64, ceiling float64) bool {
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

