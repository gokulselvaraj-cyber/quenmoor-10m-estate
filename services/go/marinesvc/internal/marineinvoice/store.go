// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineInvoiceByInvoiceNo returns every marine invoice matching the invoice no.
func (s *Store) FindMarineInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]MarineInvoice, error) {
	const q = `SELECT invoice_no, marine_ref, created_by, container_count, contact_email, peril_code
		FROM qnm.marine_invoice WHERE invoice_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []MarineInvoice
	for rows.Next() {
		var r MarineInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.MarineRef, &r.CreatedBy, &r.ContainerCount, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineInvoiceByContactEmail returns every marine invoice matching the contact email.
func (s *Store) FindMarineInvoiceByContactEmail(ctx context.Context, contactEmail string) ([]MarineInvoice, error) {
	const q = `SELECT invoice_no, marine_ref, created_by, container_count, contact_email, peril_code
		FROM qnm.marine_invoice WHERE contact_email = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindMarineInvoiceByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []MarineInvoice
	for rows.Next() {
		var r MarineInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.MarineRef, &r.CreatedBy, &r.ContainerCount, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineInvoiceByPerilCode returns every marine invoice matching the peril code.
func (s *Store) FindMarineInvoiceByPerilCode(ctx context.Context, perilCode string) ([]MarineInvoice, error) {
	const q = `SELECT invoice_no, marine_ref, created_by, container_count, contact_email, peril_code
		FROM qnm.marine_invoice WHERE peril_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineInvoiceByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []MarineInvoice
	for rows.Next() {
		var r MarineInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.MarineRef, &r.CreatedBy, &r.ContainerCount, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineInvoiceWithinLimit2 archives marine invoice before it reaches the ledger.
func IsMarineInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

