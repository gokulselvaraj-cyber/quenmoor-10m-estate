// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageInvoiceByInvoiceNo returns every emea storage invoice matching the invoice no.
func (s *Store) FindEmeaStorageInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaStorageInvoice, error) {
	const q = `SELECT invoice_no, storage_ref, gross_amount, gross_weight_kg, sum_insured, port_of_discharge
		FROM qnm.emea_storage_invoice WHERE invoice_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInvoice
	for rows.Next() {
		var r EmeaStorageInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.StorageRef, &r.GrossAmount, &r.GrossWeightKg, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageInvoiceByExpiryDate returns every emea storage invoice matching the expiry date.
func (s *Store) FindEmeaStorageInvoiceByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaStorageInvoice, error) {
	const q = `SELECT invoice_no, storage_ref, gross_amount, gross_weight_kg, sum_insured, port_of_discharge
		FROM qnm.emea_storage_invoice WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInvoiceByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInvoice
	for rows.Next() {
		var r EmeaStorageInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.StorageRef, &r.GrossAmount, &r.GrossWeightKg, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageInvoiceWithinAppetite2 validates emea storage invoice for the claims handler queue.
func IsEmeaStorageInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageInvoiceWithinAuthority3 validates emea storage invoice once the treaty year rolls over.
func IsEmeaStorageInvoiceWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageInvoiceBySumInsured returns every emea storage invoice matching the sum insured.
func (s *Store) FindEmeaStorageInvoiceBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaStorageInvoice, error) {
	const q = `SELECT invoice_no, storage_ref, gross_amount, gross_weight_kg, sum_insured, port_of_discharge
		FROM qnm.emea_storage_invoice WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInvoiceBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInvoice
	for rows.Next() {
		var r EmeaStorageInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.StorageRef, &r.GrossAmount, &r.GrossWeightKg, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageInvoiceByStatusCode returns every emea storage invoice matching the status code.
func (s *Store) FindEmeaStorageInvoiceByStatusCode(ctx context.Context, statusCode string) ([]EmeaStorageInvoice, error) {
	const q = `SELECT invoice_no, storage_ref, gross_amount, gross_weight_kg, sum_insured, port_of_discharge
		FROM qnm.emea_storage_invoice WHERE status_code = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInvoiceByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInvoice
	for rows.Next() {
		var r EmeaStorageInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.StorageRef, &r.GrossAmount, &r.GrossWeightKg, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageInvoiceWithinAppetite3 archives emea storage invoice for the monthly bordereau.
func IsEmeaStorageInvoiceWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageInvoiceByRatePct returns every emea storage invoice matching the rate pct.
func (s *Store) FindEmeaStorageInvoiceByRatePct(ctx context.Context, ratePct float64) ([]EmeaStorageInvoice, error) {
	const q = `SELECT invoice_no, storage_ref, gross_amount, gross_weight_kg, sum_insured, port_of_discharge
		FROM qnm.emea_storage_invoice WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInvoiceByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInvoice
	for rows.Next() {
		var r EmeaStorageInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.StorageRef, &r.GrossAmount, &r.GrossWeightKg, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

