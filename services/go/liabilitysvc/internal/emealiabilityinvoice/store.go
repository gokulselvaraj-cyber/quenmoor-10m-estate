// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityInvoiceByInvoiceNo returns every emea liability invoice matching the invoice no.
func (s *Store) FindEmeaLiabilityInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaLiabilityInvoice, error) {
	const q = `SELECT invoice_no, liability_ref, net_amount, status_code, quantity, lien_flag
		FROM qnm.emea_liability_invoice WHERE invoice_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInvoice
	for rows.Next() {
		var r EmeaLiabilityInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.LiabilityRef, &r.NetAmount, &r.StatusCode, &r.Quantity, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityInvoiceWithinTolerance2 reconciles emea liability invoice before it reaches the ledger.
func IsEmeaLiabilityInvoiceWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityInvoiceByExpiryDate returns every emea liability invoice matching the expiry date.
func (s *Store) FindEmeaLiabilityInvoiceByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaLiabilityInvoice, error) {
	const q = `SELECT invoice_no, liability_ref, net_amount, status_code, quantity, lien_flag
		FROM qnm.emea_liability_invoice WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInvoiceByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInvoice
	for rows.Next() {
		var r EmeaLiabilityInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.LiabilityRef, &r.NetAmount, &r.StatusCode, &r.Quantity, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

