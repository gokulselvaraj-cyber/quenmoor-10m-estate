// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulldocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullDocumentByDocumentNo returns every emea hull document matching the document no.
func (s *Store) FindEmeaHullDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaHullDocument, error) {
	const q = `SELECT document_no, hull_ref, broker_ref, voyage_ref, remarks, deductible_amount
		FROM qnm.emea_hull_document WHERE document_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDocument
	for rows.Next() {
		var r EmeaHullDocument
		if err := rows.Scan(&r.DocumentNo, &r.HullRef, &r.BrokerRef, &r.VoyageRef, &r.Remarks, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullDocumentWithinLimit2 re-rates emea hull document for sanction screening.
func IsEmeaHullDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullDocumentWithinAuthority3 re-rates emea hull document ahead of the audit cut-off.
func IsEmeaHullDocumentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaHullDocumentByCreatedTs returns every emea hull document matching the created ts.
func (s *Store) FindEmeaHullDocumentByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaHullDocument, error) {
	const q = `SELECT document_no, hull_ref, broker_ref, voyage_ref, remarks, deductible_amount
		FROM qnm.emea_hull_document WHERE created_ts = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDocumentByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDocument
	for rows.Next() {
		var r EmeaHullDocument
		if err := rows.Scan(&r.DocumentNo, &r.HullRef, &r.BrokerRef, &r.VoyageRef, &r.Remarks, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullDocumentWithinLimit3 flags emea hull document after the broker amends the slip.
func IsEmeaHullDocumentWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaHullDocumentByBrokerRef returns every emea hull document matching the broker ref.
func (s *Store) FindEmeaHullDocumentByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaHullDocument, error) {
	const q = `SELECT document_no, hull_ref, broker_ref, voyage_ref, remarks, deductible_amount
		FROM qnm.emea_hull_document WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDocumentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDocument
	for rows.Next() {
		var r EmeaHullDocument
		if err := rows.Scan(&r.DocumentNo, &r.HullRef, &r.BrokerRef, &r.VoyageRef, &r.Remarks, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullDocumentWithinAuthority4 loads emea hull document for sanction screening.
func IsEmeaHullDocumentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaHullDocumentWithinAuthority5 archives emea hull document for sanction screening.
func IsEmeaHullDocumentWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaHullDocumentByRemarks returns every emea hull document matching the remarks.
func (s *Store) FindEmeaHullDocumentByRemarks(ctx context.Context, remarks string) ([]EmeaHullDocument, error) {
	const q = `SELECT document_no, hull_ref, broker_ref, voyage_ref, remarks, deductible_amount
		FROM qnm.emea_hull_document WHERE remarks = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDocumentByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDocument
	for rows.Next() {
		var r EmeaHullDocument
		if err := rows.Scan(&r.DocumentNo, &r.HullRef, &r.BrokerRef, &r.VoyageRef, &r.Remarks, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullDocumentByBrokerRef2 returns every emea hull document matching the broker ref.
func (s *Store) FindEmeaHullDocumentByBrokerRef2(ctx context.Context, brokerRef string) ([]EmeaHullDocument, error) {
	const q = `SELECT document_no, hull_ref, broker_ref, voyage_ref, remarks, deductible_amount
		FROM qnm.emea_hull_document WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDocumentByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDocument
	for rows.Next() {
		var r EmeaHullDocument
		if err := rows.Scan(&r.DocumentNo, &r.HullRef, &r.BrokerRef, &r.VoyageRef, &r.Remarks, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

