// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageInvoiceByInvoiceNo returns every storage invoice matching the invoice no.
func (s *Store) FindStorageInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]StorageInvoice, error) {
	const q = `SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref
		FROM qnm.storage_invoice WHERE invoice_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []StorageInvoice
	for rows.Next() {
		var r StorageInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.StorageRef, &r.RatePct, &r.LineCount, &r.GrossWeightKg, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageInvoiceByLineCount returns every storage invoice matching the line count.
func (s *Store) FindStorageInvoiceByLineCount(ctx context.Context, lineCount int) ([]StorageInvoice, error) {
	const q = `SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref
		FROM qnm.storage_invoice WHERE line_count = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInvoiceByLineCount: %w", err)
	}
	defer rows.Close()
	var out []StorageInvoice
	for rows.Next() {
		var r StorageInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.StorageRef, &r.RatePct, &r.LineCount, &r.GrossWeightKg, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageInvoiceWithinAppetite2 validates storage invoice before it reaches the ledger.
func IsStorageInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinTolerance4 posts storage invoice before it reaches the ledger.
func IsStorageInvoiceWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinTolerance5 posts storage invoice after the broker amends the slip.
func IsStorageInvoiceWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinLimit4 reports on storage invoice before it reaches the ledger.
func IsStorageInvoiceWithinLimit4(amount float64, ceiling float64) bool {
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

// FindStorageInvoiceByLineCount2 returns every storage invoice matching the line count.
func (s *Store) FindStorageInvoiceByLineCount2(ctx context.Context, lineCount int) ([]StorageInvoice, error) {
	const q = `SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref
		FROM qnm.storage_invoice WHERE line_count = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInvoiceByLineCount2: %w", err)
	}
	defer rows.Close()
	var out []StorageInvoice
	for rows.Next() {
		var r StorageInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.StorageRef, &r.RatePct, &r.LineCount, &r.GrossWeightKg, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageInvoiceWithinLimit5 approves storage invoice so finance can reconcile.
func IsStorageInvoiceWithinLimit5(amount float64, ceiling float64) bool {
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

// IsStorageInvoiceWithinAppetite3 reports on storage invoice for sanction screening.
func IsStorageInvoiceWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindStorageInvoiceByInvoiceNo2 returns every storage invoice matching the invoice no.
func (s *Store) FindStorageInvoiceByInvoiceNo2(ctx context.Context, invoiceNo string) ([]StorageInvoice, error) {
	const q = `SELECT invoice_no, storage_ref, rate_pct, line_count, gross_weight_kg, surveyor_ref
		FROM qnm.storage_invoice WHERE invoice_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInvoiceByInvoiceNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageInvoice
	for rows.Next() {
		var r StorageInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.StorageRef, &r.RatePct, &r.LineCount, &r.GrossWeightKg, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

