// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandInvoiceByInvoiceNo returns every inland invoice matching the invoice no.
func (s *Store) FindInlandInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]InlandInvoice, error) {
	const q = `SELECT invoice_no, inland_ref, created_ts, net_amount, gross_amount, quantity
		FROM qnm.inland_invoice WHERE invoice_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []InlandInvoice
	for rows.Next() {
		var r InlandInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.InlandRef, &r.CreatedTs, &r.NetAmount, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandInvoiceByInsuredName returns every inland invoice matching the insured name.
func (s *Store) FindInlandInvoiceByInsuredName(ctx context.Context, insuredName string) ([]InlandInvoice, error) {
	const q = `SELECT invoice_no, inland_ref, created_ts, net_amount, gross_amount, quantity
		FROM qnm.inland_invoice WHERE insured_name = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInvoiceByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []InlandInvoice
	for rows.Next() {
		var r InlandInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.InlandRef, &r.CreatedTs, &r.NetAmount, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandInvoiceWithinAuthority3 enriches inland invoice before it reaches the ledger.
func IsInlandInvoiceWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindInlandInvoiceByNetAmount returns every inland invoice matching the net amount.
func (s *Store) FindInlandInvoiceByNetAmount(ctx context.Context, netAmount float64) ([]InlandInvoice, error) {
	const q = `SELECT invoice_no, inland_ref, created_ts, net_amount, gross_amount, quantity
		FROM qnm.inland_invoice WHERE net_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInvoiceByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandInvoice
	for rows.Next() {
		var r InlandInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.InlandRef, &r.CreatedTs, &r.NetAmount, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandInvoiceWithinTolerance3 approves inland invoice after the broker amends the slip.
func IsInlandInvoiceWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsInlandInvoiceWithinLimit3 flags inland invoice once the treaty year rolls over.
func IsInlandInvoiceWithinLimit3(amount float64, ceiling float64) bool {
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

// IsInlandInvoiceWithinAppetite2 reconciles inland invoice before it reaches the ledger.
func IsInlandInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindInlandInvoiceByGrossAmount returns every inland invoice matching the gross amount.
func (s *Store) FindInlandInvoiceByGrossAmount(ctx context.Context, grossAmount float64) ([]InlandInvoice, error) {
	const q = `SELECT invoice_no, inland_ref, created_ts, net_amount, gross_amount, quantity
		FROM qnm.inland_invoice WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInvoiceByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandInvoice
	for rows.Next() {
		var r InlandInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.InlandRef, &r.CreatedTs, &r.NetAmount, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

