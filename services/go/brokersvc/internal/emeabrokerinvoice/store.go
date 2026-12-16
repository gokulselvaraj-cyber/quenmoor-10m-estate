// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerInvoiceByInvoiceNo returns every emea broker invoice matching the invoice no.
func (s *Store) FindEmeaBrokerInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaBrokerInvoice, error) {
	const q = `SELECT invoice_no, broker_ref, cargo_class, tax_amount, created_by, net_amount
		FROM qnm.emea_broker_invoice WHERE invoice_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInvoice
	for rows.Next() {
		var r EmeaBrokerInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.BrokerRef, &r.CargoClass, &r.TaxAmount, &r.CreatedBy, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerInvoiceBySumInsured returns every emea broker invoice matching the sum insured.
func (s *Store) FindEmeaBrokerInvoiceBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaBrokerInvoice, error) {
	const q = `SELECT invoice_no, broker_ref, cargo_class, tax_amount, created_by, net_amount
		FROM qnm.emea_broker_invoice WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInvoiceBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInvoice
	for rows.Next() {
		var r EmeaBrokerInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.BrokerRef, &r.CargoClass, &r.TaxAmount, &r.CreatedBy, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerInvoiceWithinLimit2 approves emea broker invoice for the quarter-end accrual.
func IsEmeaBrokerInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInvoiceWithinAppetite2 allocates emea broker invoice for the nightly close.
func IsEmeaBrokerInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

