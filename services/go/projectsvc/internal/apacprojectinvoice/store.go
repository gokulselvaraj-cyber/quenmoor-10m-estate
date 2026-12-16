// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac project invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectInvoiceByInvoiceNo returns every apac project invoice matching the invoice no.
func (s *Store) FindApacProjectInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]ApacProjectInvoice, error) {
	const q = `SELECT invoice_no, project_ref, gross_amount, port_of_discharge, rate_pct, remarks
		FROM qnm.apac_project_invoice WHERE invoice_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectInvoice
	for rows.Next() {
		var r ApacProjectInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ProjectRef, &r.GrossAmount, &r.PortOfDischarge, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectInvoiceWithinAppetite2 re-rates apac project invoice for the quarter-end accrual.
func IsApacProjectInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacProjectInvoiceWithinAuthority7 approves apac project invoice before it reaches the ledger.
func IsApacProjectInvoiceWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsApacProjectInvoiceWithinLimit2 reconciles apac project invoice when the surveyor report arrives.
func IsApacProjectInvoiceWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

