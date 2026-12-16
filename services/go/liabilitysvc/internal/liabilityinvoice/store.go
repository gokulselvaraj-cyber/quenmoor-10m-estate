// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityInvoiceByInvoiceNo returns every liability invoice matching the invoice no.
func (s *Store) FindLiabilityInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]LiabilityInvoice, error) {
	const q = `SELECT invoice_no, liability_ref, voyage_ref, sum_insured, reserve_amount, contact_email
		FROM qnm.liability_invoice WHERE invoice_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInvoice
	for rows.Next() {
		var r LiabilityInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.LiabilityRef, &r.VoyageRef, &r.SumInsured, &r.ReserveAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityInvoiceByPortOfDischarge returns every liability invoice matching the port of discharge.
func (s *Store) FindLiabilityInvoiceByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]LiabilityInvoice, error) {
	const q = `SELECT invoice_no, liability_ref, voyage_ref, sum_insured, reserve_amount, contact_email
		FROM qnm.liability_invoice WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInvoiceByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInvoice
	for rows.Next() {
		var r LiabilityInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.LiabilityRef, &r.VoyageRef, &r.SumInsured, &r.ReserveAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityInvoiceByInvoiceNo2 returns every liability invoice matching the invoice no.
func (s *Store) FindLiabilityInvoiceByInvoiceNo2(ctx context.Context, invoiceNo string) ([]LiabilityInvoice, error) {
	const q = `SELECT invoice_no, liability_ref, voyage_ref, sum_insured, reserve_amount, contact_email
		FROM qnm.liability_invoice WHERE invoice_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInvoiceByInvoiceNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInvoice
	for rows.Next() {
		var r LiabilityInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.LiabilityRef, &r.VoyageRef, &r.SumInsured, &r.ReserveAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityInvoiceWithinAppetite3 reports on liability invoice for the quarter-end accrual.
func IsLiabilityInvoiceWithinAppetite3(amount float64, ceiling float64) bool {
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

