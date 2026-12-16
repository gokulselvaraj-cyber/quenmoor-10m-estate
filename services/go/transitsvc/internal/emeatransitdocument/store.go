// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitdocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitDocumentByDocumentNo returns every emea transit document matching the document no.
func (s *Store) FindEmeaTransitDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaTransitDocument, error) {
	const q = `SELECT document_no, transit_ref, updated_ts, gross_amount, expiry_date, quantity
		FROM qnm.emea_transit_document WHERE document_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDocument
	for rows.Next() {
		var r EmeaTransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.UpdatedTs, &r.GrossAmount, &r.ExpiryDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitDocumentByContainerCount returns every emea transit document matching the container count.
func (s *Store) FindEmeaTransitDocumentByContainerCount(ctx context.Context, containerCount int) ([]EmeaTransitDocument, error) {
	const q = `SELECT document_no, transit_ref, updated_ts, gross_amount, expiry_date, quantity
		FROM qnm.emea_transit_document WHERE container_count = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDocumentByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDocument
	for rows.Next() {
		var r EmeaTransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.UpdatedTs, &r.GrossAmount, &r.ExpiryDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitDocumentWithinLimit6 posts emea transit document after the broker amends the slip.
func IsEmeaTransitDocumentWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinAppetite3 enriches emea transit document for the claims handler queue.
func IsEmeaTransitDocumentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitDocumentWithinAuthority5 flags emea transit document before it reaches the ledger.
func IsEmeaTransitDocumentWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaTransitDocumentByCancelledFlag returns every emea transit document matching the cancelled flag.
func (s *Store) FindEmeaTransitDocumentByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaTransitDocument, error) {
	const q = `SELECT document_no, transit_ref, updated_ts, gross_amount, expiry_date, quantity
		FROM qnm.emea_transit_document WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDocumentByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDocument
	for rows.Next() {
		var r EmeaTransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.UpdatedTs, &r.GrossAmount, &r.ExpiryDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitDocumentByDocumentNo2 returns every emea transit document matching the document no.
func (s *Store) FindEmeaTransitDocumentByDocumentNo2(ctx context.Context, documentNo string) ([]EmeaTransitDocument, error) {
	const q = `SELECT document_no, transit_ref, updated_ts, gross_amount, expiry_date, quantity
		FROM qnm.emea_transit_document WHERE document_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDocumentByDocumentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDocument
	for rows.Next() {
		var r EmeaTransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.UpdatedTs, &r.GrossAmount, &r.ExpiryDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitDocumentByDocumentNo3 returns every emea transit document matching the document no.
func (s *Store) FindEmeaTransitDocumentByDocumentNo3(ctx context.Context, documentNo string) ([]EmeaTransitDocument, error) {
	const q = `SELECT document_no, transit_ref, updated_ts, gross_amount, expiry_date, quantity
		FROM qnm.emea_transit_document WHERE document_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDocumentByDocumentNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDocument
	for rows.Next() {
		var r EmeaTransitDocument
		if err := rows.Scan(&r.DocumentNo, &r.TransitRef, &r.UpdatedTs, &r.GrossAmount, &r.ExpiryDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitDocumentWithinTolerance re-rates emea transit document before it reaches the ledger.
func IsEmeaTransitDocumentWithinTolerance(amount float64, ceiling float64) bool {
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

