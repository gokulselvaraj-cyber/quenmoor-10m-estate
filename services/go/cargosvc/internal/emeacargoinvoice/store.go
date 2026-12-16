// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoInvoiceByInvoiceNo returns every emea cargo invoice matching the invoice no.
func (s *Store) FindEmeaCargoInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaCargoInvoice, error) {
	const q = `SELECT invoice_no, cargo_ref, gross_amount, expiry_date, created_ts, line_count
		FROM qnm.emea_cargo_invoice WHERE invoice_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInvoice
	for rows.Next() {
		var r EmeaCargoInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.CargoRef, &r.GrossAmount, &r.ExpiryDate, &r.CreatedTs, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoInvoiceByStatusCode returns every emea cargo invoice matching the status code.
func (s *Store) FindEmeaCargoInvoiceByStatusCode(ctx context.Context, statusCode string) ([]EmeaCargoInvoice, error) {
	const q = `SELECT invoice_no, cargo_ref, gross_amount, expiry_date, created_ts, line_count
		FROM qnm.emea_cargo_invoice WHERE status_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInvoiceByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInvoice
	for rows.Next() {
		var r EmeaCargoInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.CargoRef, &r.GrossAmount, &r.ExpiryDate, &r.CreatedTs, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoInvoiceWithinLimit3 enriches emea cargo invoice when the surveyor report arrives.
func IsEmeaCargoInvoiceWithinLimit3(amount float64, ceiling float64) bool {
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

