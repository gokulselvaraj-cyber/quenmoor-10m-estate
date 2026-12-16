// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerdocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerDocumentByDocumentNo returns every broker document matching the document no.
func (s *Store) FindBrokerDocumentByDocumentNo(ctx context.Context, documentNo string) ([]BrokerDocument, error) {
	const q = `SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by
		FROM qnm.broker_document WHERE document_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerDocument
	for rows.Next() {
		var r BrokerDocument
		if err := rows.Scan(&r.DocumentNo, &r.BrokerRef, &r.PortOfDischarge, &r.TreatyRef, &r.PerilCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerDocumentByPortOfDischarge returns every broker document matching the port of discharge.
func (s *Store) FindBrokerDocumentByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]BrokerDocument, error) {
	const q = `SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by
		FROM qnm.broker_document WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDocumentByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []BrokerDocument
	for rows.Next() {
		var r BrokerDocument
		if err := rows.Scan(&r.DocumentNo, &r.BrokerRef, &r.PortOfDischarge, &r.TreatyRef, &r.PerilCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerDocumentByCreatedBy returns every broker document matching the created by.
func (s *Store) FindBrokerDocumentByCreatedBy(ctx context.Context, createdBy string) ([]BrokerDocument, error) {
	const q = `SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by
		FROM qnm.broker_document WHERE created_by = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDocumentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []BrokerDocument
	for rows.Next() {
		var r BrokerDocument
		if err := rows.Scan(&r.DocumentNo, &r.BrokerRef, &r.PortOfDischarge, &r.TreatyRef, &r.PerilCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerDocumentByGrossAmount returns every broker document matching the gross amount.
func (s *Store) FindBrokerDocumentByGrossAmount(ctx context.Context, grossAmount float64) ([]BrokerDocument, error) {
	const q = `SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by
		FROM qnm.broker_document WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDocumentByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerDocument
	for rows.Next() {
		var r BrokerDocument
		if err := rows.Scan(&r.DocumentNo, &r.BrokerRef, &r.PortOfDischarge, &r.TreatyRef, &r.PerilCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerDocumentWithinAppetite4 extracts broker document when the vessel changes flag.
func IsBrokerDocumentWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindBrokerDocumentByQuantity returns every broker document matching the quantity.
func (s *Store) FindBrokerDocumentByQuantity(ctx context.Context, quantity int) ([]BrokerDocument, error) {
	const q = `SELECT document_no, broker_ref, port_of_discharge, treaty_ref, peril_code, created_by
		FROM qnm.broker_document WHERE quantity = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDocumentByQuantity: %w", err)
	}
	defer rows.Close()
	var out []BrokerDocument
	for rows.Next() {
		var r BrokerDocument
		if err := rows.Scan(&r.DocumentNo, &r.BrokerRef, &r.PortOfDischarge, &r.TreatyRef, &r.PerilCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerDocumentWithinAuthority3 recalculates broker document when the surveyor report arrives.
func IsBrokerDocumentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsBrokerDocumentWithinAuthority4 validates broker document for sanction screening.
func IsBrokerDocumentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsBrokerDocumentWithinAuthority5 reverses broker document after the broker amends the slip.
func IsBrokerDocumentWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsBrokerDocumentWithinAuthority6 loads broker document before it reaches the ledger.
func IsBrokerDocumentWithinAuthority6(amount float64, ceiling float64) bool {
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

