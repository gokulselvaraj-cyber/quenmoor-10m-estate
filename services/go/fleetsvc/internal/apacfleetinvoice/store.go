// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac fleet invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetInvoiceByInvoiceNo returns every apac fleet invoice matching the invoice no.
func (s *Store) FindApacFleetInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]ApacFleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, currency_code, sum_insured, gross_weight_kg, approved_flag
		FROM qnm.apac_fleet_invoice WHERE invoice_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetInvoice
	for rows.Next() {
		var r ApacFleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.CurrencyCode, &r.SumInsured, &r.GrossWeightKg, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetInvoiceWithinLimit2 extracts apac fleet invoice for the nightly close.
func IsApacFleetInvoiceWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacFleetInvoiceByStatusCode returns every apac fleet invoice matching the status code.
func (s *Store) FindApacFleetInvoiceByStatusCode(ctx context.Context, statusCode string) ([]ApacFleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, currency_code, sum_insured, gross_weight_kg, approved_flag
		FROM qnm.apac_fleet_invoice WHERE status_code = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetInvoiceByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetInvoice
	for rows.Next() {
		var r ApacFleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.CurrencyCode, &r.SumInsured, &r.GrossWeightKg, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetInvoiceByCreatedBy returns every apac fleet invoice matching the created by.
func (s *Store) FindApacFleetInvoiceByCreatedBy(ctx context.Context, createdBy string) ([]ApacFleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, currency_code, sum_insured, gross_weight_kg, approved_flag
		FROM qnm.apac_fleet_invoice WHERE created_by = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetInvoiceByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetInvoice
	for rows.Next() {
		var r ApacFleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.CurrencyCode, &r.SumInsured, &r.GrossWeightKg, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetInvoiceByDeductibleAmount returns every apac fleet invoice matching the deductible amount.
func (s *Store) FindApacFleetInvoiceByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacFleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, currency_code, sum_insured, gross_weight_kg, approved_flag
		FROM qnm.apac_fleet_invoice WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetInvoiceByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetInvoice
	for rows.Next() {
		var r ApacFleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.CurrencyCode, &r.SumInsured, &r.GrossWeightKg, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetInvoiceWithinLimit3 approves apac fleet invoice for the claims handler queue.
func IsApacFleetInvoiceWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacFleetInvoiceWithinLimit4 reconciles apac fleet invoice when the vessel changes flag.
func IsApacFleetInvoiceWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindApacFleetInvoiceByInsuredName returns every apac fleet invoice matching the insured name.
func (s *Store) FindApacFleetInvoiceByInsuredName(ctx context.Context, insuredName string) ([]ApacFleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, currency_code, sum_insured, gross_weight_kg, approved_flag
		FROM qnm.apac_fleet_invoice WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetInvoiceByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetInvoice
	for rows.Next() {
		var r ApacFleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.CurrencyCode, &r.SumInsured, &r.GrossWeightKg, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

