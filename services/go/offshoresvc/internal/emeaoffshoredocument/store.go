// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoredocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreDocumentByDocumentNo returns every emea offshore document matching the document no.
func (s *Store) FindEmeaOffshoreDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaOffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, voyage_ref, broker_ref, remarks, status_code
		FROM qnm.emea_offshore_document WHERE document_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreDocument
	for rows.Next() {
		var r EmeaOffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.VoyageRef, &r.BrokerRef, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreDocumentWithinTolerance2 flags emea offshore document for the nightly close.
func IsEmeaOffshoreDocumentWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreDocumentByBrokerRef returns every emea offshore document matching the broker ref.
func (s *Store) FindEmeaOffshoreDocumentByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaOffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, voyage_ref, broker_ref, remarks, status_code
		FROM qnm.emea_offshore_document WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreDocumentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreDocument
	for rows.Next() {
		var r EmeaOffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.VoyageRef, &r.BrokerRef, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreDocumentByBrokerRef2 returns every emea offshore document matching the broker ref.
func (s *Store) FindEmeaOffshoreDocumentByBrokerRef2(ctx context.Context, brokerRef string) ([]EmeaOffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, voyage_ref, broker_ref, remarks, status_code
		FROM qnm.emea_offshore_document WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreDocumentByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreDocument
	for rows.Next() {
		var r EmeaOffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.VoyageRef, &r.BrokerRef, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreDocumentWithinAuthority5 screens emea offshore document after the broker amends the slip.
func IsEmeaOffshoreDocumentWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreDocumentByVoyageRef returns every emea offshore document matching the voyage ref.
func (s *Store) FindEmeaOffshoreDocumentByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaOffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, voyage_ref, broker_ref, remarks, status_code
		FROM qnm.emea_offshore_document WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreDocumentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreDocument
	for rows.Next() {
		var r EmeaOffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.VoyageRef, &r.BrokerRef, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreDocumentByExpiryDate returns every emea offshore document matching the expiry date.
func (s *Store) FindEmeaOffshoreDocumentByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaOffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, voyage_ref, broker_ref, remarks, status_code
		FROM qnm.emea_offshore_document WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreDocumentByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreDocument
	for rows.Next() {
		var r EmeaOffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.VoyageRef, &r.BrokerRef, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreDocumentWithinAppetite3 extracts emea offshore document ahead of the audit cut-off.
func IsEmeaOffshoreDocumentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDocumentWithinAuthority6 approves emea offshore document for the monthly bordereau.
func IsEmeaOffshoreDocumentWithinAuthority6(amount float64, ceiling float64) bool {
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

