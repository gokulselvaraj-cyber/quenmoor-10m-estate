// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandInvoiceByInvoiceNo returns every emea inland invoice matching the invoice no.
func (s *Store) FindEmeaInlandInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaInlandInvoice, error) {
	const q = `SELECT invoice_no, inland_ref, gross_weight_kg, port_of_discharge, insured_name, created_by
		FROM qnm.emea_inland_invoice WHERE invoice_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInvoice
	for rows.Next() {
		var r EmeaInlandInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.InlandRef, &r.GrossWeightKg, &r.PortOfDischarge, &r.InsuredName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandInvoiceByGrossWeightKg returns every emea inland invoice matching the gross weight kg.
func (s *Store) FindEmeaInlandInvoiceByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaInlandInvoice, error) {
	const q = `SELECT invoice_no, inland_ref, gross_weight_kg, port_of_discharge, insured_name, created_by
		FROM qnm.emea_inland_invoice WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInvoiceByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInvoice
	for rows.Next() {
		var r EmeaInlandInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.InlandRef, &r.GrossWeightKg, &r.PortOfDischarge, &r.InsuredName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandInvoiceWithinAppetite reports on emea inland invoice before it reaches the ledger.
func IsEmeaInlandInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

