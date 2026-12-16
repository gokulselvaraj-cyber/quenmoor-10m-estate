// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetInvoiceByInvoiceNo returns every fleet invoice matching the invoice no.
func (s *Store) FindFleetInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]FleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag
		FROM qnm.fleet_invoice WHERE invoice_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []FleetInvoice
	for rows.Next() {
		var r FleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.ReserveAmount, &r.SumInsured, &r.GrossAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetInvoiceByPerilCode returns every fleet invoice matching the peril code.
func (s *Store) FindFleetInvoiceByPerilCode(ctx context.Context, perilCode string) ([]FleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag
		FROM qnm.fleet_invoice WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInvoiceByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []FleetInvoice
	for rows.Next() {
		var r FleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.ReserveAmount, &r.SumInsured, &r.GrossAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetInvoiceByInvoiceNo2 returns every fleet invoice matching the invoice no.
func (s *Store) FindFleetInvoiceByInvoiceNo2(ctx context.Context, invoiceNo string) ([]FleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag
		FROM qnm.fleet_invoice WHERE invoice_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInvoiceByInvoiceNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetInvoice
	for rows.Next() {
		var r FleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.ReserveAmount, &r.SumInsured, &r.GrossAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetInvoiceWithinAuthority2 posts fleet invoice before it reaches the ledger.
func IsFleetInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindFleetInvoiceByGrossWeightKg returns every fleet invoice matching the gross weight kg.
func (s *Store) FindFleetInvoiceByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]FleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag
		FROM qnm.fleet_invoice WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInvoiceByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []FleetInvoice
	for rows.Next() {
		var r FleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.ReserveAmount, &r.SumInsured, &r.GrossAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetInvoiceBySumInsured returns every fleet invoice matching the sum insured.
func (s *Store) FindFleetInvoiceBySumInsured(ctx context.Context, sumInsured float64) ([]FleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag
		FROM qnm.fleet_invoice WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInvoiceBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []FleetInvoice
	for rows.Next() {
		var r FleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.ReserveAmount, &r.SumInsured, &r.GrossAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetInvoiceWithinAppetite recalculates fleet invoice before it reaches the ledger.
func IsFleetInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

