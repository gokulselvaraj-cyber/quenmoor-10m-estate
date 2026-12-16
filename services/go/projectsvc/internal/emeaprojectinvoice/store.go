// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectInvoiceByInvoiceNo returns every emea project invoice matching the invoice no.
func (s *Store) FindEmeaProjectInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaProjectInvoice, error) {
	const q = `SELECT invoice_no, project_ref, effective_date, contact_email, container_count, surveyor_ref
		FROM qnm.emea_project_invoice WHERE invoice_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInvoice
	for rows.Next() {
		var r EmeaProjectInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ProjectRef, &r.EffectiveDate, &r.ContactEmail, &r.ContainerCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectInvoiceBySurveyorRef returns every emea project invoice matching the surveyor ref.
func (s *Store) FindEmeaProjectInvoiceBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaProjectInvoice, error) {
	const q = `SELECT invoice_no, project_ref, effective_date, contact_email, container_count, surveyor_ref
		FROM qnm.emea_project_invoice WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInvoiceBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInvoice
	for rows.Next() {
		var r EmeaProjectInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ProjectRef, &r.EffectiveDate, &r.ContactEmail, &r.ContainerCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectInvoiceWithinTolerance4 re-rates emea project invoice for the quarter-end accrual.
func IsEmeaProjectInvoiceWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectInvoiceByContainerCount returns every emea project invoice matching the container count.
func (s *Store) FindEmeaProjectInvoiceByContainerCount(ctx context.Context, containerCount int) ([]EmeaProjectInvoice, error) {
	const q = `SELECT invoice_no, project_ref, effective_date, contact_email, container_count, surveyor_ref
		FROM qnm.emea_project_invoice WHERE container_count = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInvoiceByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInvoice
	for rows.Next() {
		var r EmeaProjectInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ProjectRef, &r.EffectiveDate, &r.ContactEmail, &r.ContainerCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectInvoiceWithinAppetite3 posts emea project invoice for the monthly bordereau.
func IsEmeaProjectInvoiceWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaProjectInvoiceByVoyageRef returns every emea project invoice matching the voyage ref.
func (s *Store) FindEmeaProjectInvoiceByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaProjectInvoice, error) {
	const q = `SELECT invoice_no, project_ref, effective_date, contact_email, container_count, surveyor_ref
		FROM qnm.emea_project_invoice WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInvoiceByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInvoice
	for rows.Next() {
		var r EmeaProjectInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ProjectRef, &r.EffectiveDate, &r.ContactEmail, &r.ContainerCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectInvoiceWithinTolerance5 posts emea project invoice for the nightly close.
func IsEmeaProjectInvoiceWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInvoiceWithinAuthority3 reverses emea project invoice for sanction screening.
func IsEmeaProjectInvoiceWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaProjectInvoiceWithinAuthority4 posts emea project invoice for the nightly close.
func IsEmeaProjectInvoiceWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectInvoiceByInvoiceNo2 returns every emea project invoice matching the invoice no.
func (s *Store) FindEmeaProjectInvoiceByInvoiceNo2(ctx context.Context, invoiceNo string) ([]EmeaProjectInvoice, error) {
	const q = `SELECT invoice_no, project_ref, effective_date, contact_email, container_count, surveyor_ref
		FROM qnm.emea_project_invoice WHERE invoice_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInvoiceByInvoiceNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInvoice
	for rows.Next() {
		var r EmeaProjectInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ProjectRef, &r.EffectiveDate, &r.ContactEmail, &r.ContainerCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

