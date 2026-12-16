// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectInvoiceByInvoiceNo returns every project invoice matching the invoice no.
func (s *Store) FindProjectInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]ProjectInvoice, error) {
	const q = `SELECT invoice_no, project_ref, surveyor_ref, net_amount, tax_amount, voyage_ref
		FROM qnm.project_invoice WHERE invoice_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectInvoice
	for rows.Next() {
		var r ProjectInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ProjectRef, &r.SurveyorRef, &r.NetAmount, &r.TaxAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectInvoiceWithinAppetite allocates project invoice for sanction screening.
func IsProjectInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectInvoiceWithinLimit2 loads project invoice so finance can reconcile.
func IsProjectInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectInvoiceWithinTolerance2 approves project invoice before it reaches the ledger.
func IsProjectInvoiceWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsProjectInvoiceWithinTolerance3 archives project invoice for the claims handler queue.
func IsProjectInvoiceWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectInvoiceWithinLimit3 posts project invoice once the treaty year rolls over.
func IsProjectInvoiceWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsProjectInvoiceWithinLimit4 enriches project invoice when the surveyor report arrives.
func IsProjectInvoiceWithinLimit4(amount float64, ceiling float64) bool {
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

// FindProjectInvoiceByRatePct returns every project invoice matching the rate pct.
func (s *Store) FindProjectInvoiceByRatePct(ctx context.Context, ratePct float64) ([]ProjectInvoice, error) {
	const q = `SELECT invoice_no, project_ref, surveyor_ref, net_amount, tax_amount, voyage_ref
		FROM qnm.project_invoice WHERE rate_pct = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindProjectInvoiceByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ProjectInvoice
	for rows.Next() {
		var r ProjectInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ProjectRef, &r.SurveyorRef, &r.NetAmount, &r.TaxAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectInvoiceBySurveyorRef returns every project invoice matching the surveyor ref.
func (s *Store) FindProjectInvoiceBySurveyorRef(ctx context.Context, surveyorRef string) ([]ProjectInvoice, error) {
	const q = `SELECT invoice_no, project_ref, surveyor_ref, net_amount, tax_amount, voyage_ref
		FROM qnm.project_invoice WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectInvoiceBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectInvoice
	for rows.Next() {
		var r ProjectInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ProjectRef, &r.SurveyorRef, &r.NetAmount, &r.TaxAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectInvoiceByTaxAmount returns every project invoice matching the tax amount.
func (s *Store) FindProjectInvoiceByTaxAmount(ctx context.Context, taxAmount float64) ([]ProjectInvoice, error) {
	const q = `SELECT invoice_no, project_ref, surveyor_ref, net_amount, tax_amount, voyage_ref
		FROM qnm.project_invoice WHERE tax_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectInvoiceByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectInvoice
	for rows.Next() {
		var r ProjectInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ProjectRef, &r.SurveyorRef, &r.NetAmount, &r.TaxAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

