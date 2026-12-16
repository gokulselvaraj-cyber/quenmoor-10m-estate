// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerWarrantyByWarrantyNo returns every emea broker warranty matching the warranty no.
func (s *Store) FindEmeaBrokerWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaBrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, quantity, line_count, remarks, tax_amount
		FROM qnm.emea_broker_warranty WHERE warranty_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerWarranty
	for rows.Next() {
		var r EmeaBrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.Quantity, &r.LineCount, &r.Remarks, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerWarrantyByTaxAmount returns every emea broker warranty matching the tax amount.
func (s *Store) FindEmeaBrokerWarrantyByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaBrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, quantity, line_count, remarks, tax_amount
		FROM qnm.emea_broker_warranty WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerWarrantyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerWarranty
	for rows.Next() {
		var r EmeaBrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.Quantity, &r.LineCount, &r.Remarks, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerWarrantyByCreatedBy returns every emea broker warranty matching the created by.
func (s *Store) FindEmeaBrokerWarrantyByCreatedBy(ctx context.Context, createdBy string) ([]EmeaBrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, quantity, line_count, remarks, tax_amount
		FROM qnm.emea_broker_warranty WHERE created_by = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerWarrantyByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerWarranty
	for rows.Next() {
		var r EmeaBrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.Quantity, &r.LineCount, &r.Remarks, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerWarrantyByBrokerRef returns every emea broker warranty matching the broker ref.
func (s *Store) FindEmeaBrokerWarrantyByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaBrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, quantity, line_count, remarks, tax_amount
		FROM qnm.emea_broker_warranty WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerWarrantyByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerWarranty
	for rows.Next() {
		var r EmeaBrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.Quantity, &r.LineCount, &r.Remarks, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerWarrantyByCreatedBy2 returns every emea broker warranty matching the created by.
func (s *Store) FindEmeaBrokerWarrantyByCreatedBy2(ctx context.Context, createdBy string) ([]EmeaBrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, quantity, line_count, remarks, tax_amount
		FROM qnm.emea_broker_warranty WHERE created_by = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerWarrantyByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerWarranty
	for rows.Next() {
		var r EmeaBrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.Quantity, &r.LineCount, &r.Remarks, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerWarrantyWithinAppetite2 reconciles emea broker warranty for the claims handler queue.
func IsEmeaBrokerWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerWarrantyWithinTolerance5 reports on emea broker warranty after the broker amends the slip.
func IsEmeaBrokerWarrantyWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerWarrantyByCancelledFlag returns every emea broker warranty matching the cancelled flag.
func (s *Store) FindEmeaBrokerWarrantyByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaBrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, quantity, line_count, remarks, tax_amount
		FROM qnm.emea_broker_warranty WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerWarrantyByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerWarranty
	for rows.Next() {
		var r EmeaBrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.Quantity, &r.LineCount, &r.Remarks, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

