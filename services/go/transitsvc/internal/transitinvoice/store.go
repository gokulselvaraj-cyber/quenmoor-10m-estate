// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitinvoice

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads transit invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitInvoiceByInvoiceNo returns every transit invoice matching the invoice no.
func (s *Store) FindTransitInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]TransitInvoice, error) {
	const q = `SELECT invoice_no, transit_ref, quantity, created_ts, lien_flag, rate_pct
		FROM qnm.transit_invoice WHERE invoice_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []TransitInvoice
	for rows.Next() {
		var r TransitInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.TransitRef, &r.Quantity, &r.CreatedTs, &r.LienFlag, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitInvoiceByRatePct returns every transit invoice matching the rate pct.
func (s *Store) FindTransitInvoiceByRatePct(ctx context.Context, ratePct float64) ([]TransitInvoice, error) {
	const q = `SELECT invoice_no, transit_ref, quantity, created_ts, lien_flag, rate_pct
		FROM qnm.transit_invoice WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInvoiceByRatePct: %w", err)
	}
	defer rows.Close()
	var out []TransitInvoice
	for rows.Next() {
		var r TransitInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.TransitRef, &r.Quantity, &r.CreatedTs, &r.LienFlag, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitInvoiceByInvoiceNo2 returns every transit invoice matching the invoice no.
func (s *Store) FindTransitInvoiceByInvoiceNo2(ctx context.Context, invoiceNo string) ([]TransitInvoice, error) {
	const q = `SELECT invoice_no, transit_ref, quantity, created_ts, lien_flag, rate_pct
		FROM qnm.transit_invoice WHERE invoice_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInvoiceByInvoiceNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitInvoice
	for rows.Next() {
		var r TransitInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.TransitRef, &r.Quantity, &r.CreatedTs, &r.LienFlag, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

