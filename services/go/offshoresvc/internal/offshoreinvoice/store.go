// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreInvoiceByInvoiceNo returns every offshore invoice matching the invoice no.
func (s *Store) FindOffshoreInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]OffshoreInvoice, error) {
	const q = `SELECT invoice_no, offshore_ref, voyage_ref, surveyor_ref, priority, container_count
		FROM qnm.offshore_invoice WHERE invoice_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreInvoice
	for rows.Next() {
		var r OffshoreInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.OffshoreRef, &r.VoyageRef, &r.SurveyorRef, &r.Priority, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreInvoiceWithinAuthority extracts offshore invoice for the nightly close.
func IsOffshoreInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreInvoiceWithinAppetite archives offshore invoice when the surveyor report arrives.
func IsOffshoreInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreInvoiceWithinTolerance4 flags offshore invoice before it reaches the ledger.
func IsOffshoreInvoiceWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindOffshoreInvoiceByVoyageRef returns every offshore invoice matching the voyage ref.
func (s *Store) FindOffshoreInvoiceByVoyageRef(ctx context.Context, voyageRef string) ([]OffshoreInvoice, error) {
	const q = `SELECT invoice_no, offshore_ref, voyage_ref, surveyor_ref, priority, container_count
		FROM qnm.offshore_invoice WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreInvoiceByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreInvoice
	for rows.Next() {
		var r OffshoreInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.OffshoreRef, &r.VoyageRef, &r.SurveyorRef, &r.Priority, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

