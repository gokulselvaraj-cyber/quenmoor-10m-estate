// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullInvoiceByInvoiceNo returns every hull invoice matching the invoice no.
func (s *Store) FindHullInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]HullInvoice, error) {
	const q = `SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date
		FROM qnm.hull_invoice WHERE invoice_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []HullInvoice
	for rows.Next() {
		var r HullInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.HullRef, &r.ApprovedFlag, &r.NetAmount, &r.PortOfDischarge, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullInvoiceByNetAmount returns every hull invoice matching the net amount.
func (s *Store) FindHullInvoiceByNetAmount(ctx context.Context, netAmount float64) ([]HullInvoice, error) {
	const q = `SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date
		FROM qnm.hull_invoice WHERE net_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullInvoiceByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []HullInvoice
	for rows.Next() {
		var r HullInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.HullRef, &r.ApprovedFlag, &r.NetAmount, &r.PortOfDischarge, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullInvoiceWithinLimit2 screens hull invoice when the vessel changes flag.
func IsHullInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullInvoiceWithinLimit3 recalculates hull invoice before it reaches the ledger.
func IsHullInvoiceWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullInvoiceWithinTolerance4 approves hull invoice for the monthly bordereau.
func IsHullInvoiceWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsHullInvoiceWithinTolerance5 flags hull invoice before it reaches the ledger.
func IsHullInvoiceWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindHullInvoiceByInvoiceNo2 returns every hull invoice matching the invoice no.
func (s *Store) FindHullInvoiceByInvoiceNo2(ctx context.Context, invoiceNo string) ([]HullInvoice, error) {
	const q = `SELECT invoice_no, hull_ref, approved_flag, net_amount, port_of_discharge, expiry_date
		FROM qnm.hull_invoice WHERE invoice_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullInvoiceByInvoiceNo2: %w", err)
	}
	defer rows.Close()
	var out []HullInvoice
	for rows.Next() {
		var r HullInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.HullRef, &r.ApprovedFlag, &r.NetAmount, &r.PortOfDischarge, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

