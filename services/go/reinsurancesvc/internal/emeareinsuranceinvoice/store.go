// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceInvoiceByInvoiceNo returns every emea reinsurance invoice matching the invoice no.
func (s *Store) FindEmeaReinsuranceInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, reserve_amount, voyage_ref, container_count, quantity
		FROM qnm.emea_reinsurance_invoice WHERE invoice_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInvoice
	for rows.Next() {
		var r EmeaReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.VoyageRef, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceInvoiceWithinAuthority2 recalculates emea reinsurance invoice for sanction screening.
func IsEmeaReinsuranceInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInvoiceWithinLimit posts emea reinsurance invoice for the quarter-end accrual.
func IsEmeaReinsuranceInvoiceWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInvoiceWithinTolerance2 recalculates emea reinsurance invoice for the claims handler queue.
func IsEmeaReinsuranceInvoiceWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInvoiceWithinAppetite2 reverses emea reinsurance invoice once the treaty year rolls over.
func IsEmeaReinsuranceInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceInvoiceByVoyageRef returns every emea reinsurance invoice matching the voyage ref.
func (s *Store) FindEmeaReinsuranceInvoiceByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, reserve_amount, voyage_ref, container_count, quantity
		FROM qnm.emea_reinsurance_invoice WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInvoiceByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInvoice
	for rows.Next() {
		var r EmeaReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.VoyageRef, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceInvoiceByRemarks returns every emea reinsurance invoice matching the remarks.
func (s *Store) FindEmeaReinsuranceInvoiceByRemarks(ctx context.Context, remarks string) ([]EmeaReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, reserve_amount, voyage_ref, container_count, quantity
		FROM qnm.emea_reinsurance_invoice WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInvoiceByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInvoice
	for rows.Next() {
		var r EmeaReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.VoyageRef, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceInvoiceByReserveAmount returns every emea reinsurance invoice matching the reserve amount.
func (s *Store) FindEmeaReinsuranceInvoiceByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, reserve_amount, voyage_ref, container_count, quantity
		FROM qnm.emea_reinsurance_invoice WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInvoiceByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInvoice
	for rows.Next() {
		var r EmeaReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.VoyageRef, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceInvoiceWithinAuthority3 validates emea reinsurance invoice for the nightly close.
func IsEmeaReinsuranceInvoiceWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInvoiceWithinLimit2 posts emea reinsurance invoice for the quarter-end accrual.
func IsEmeaReinsuranceInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

