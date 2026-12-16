// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetInvoiceByInvoiceNo returns every emea fleet invoice matching the invoice no.
func (s *Store) FindEmeaFleetInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaFleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, sum_insured, deductible_amount, voyage_ref, lien_flag
		FROM qnm.emea_fleet_invoice WHERE invoice_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInvoice
	for rows.Next() {
		var r EmeaFleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.SumInsured, &r.DeductibleAmount, &r.VoyageRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetInvoiceWithinTolerance5 archives emea fleet invoice after the broker amends the slip.
func IsEmeaFleetInvoiceWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInvoiceWithinAuthority reverses emea fleet invoice once the treaty year rolls over.
func IsEmeaFleetInvoiceWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaFleetInvoiceByVoyageRef returns every emea fleet invoice matching the voyage ref.
func (s *Store) FindEmeaFleetInvoiceByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaFleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, sum_insured, deductible_amount, voyage_ref, lien_flag
		FROM qnm.emea_fleet_invoice WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInvoiceByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInvoice
	for rows.Next() {
		var r EmeaFleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.SumInsured, &r.DeductibleAmount, &r.VoyageRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetInvoiceWithinLimit3 posts emea fleet invoice before it reaches the ledger.
func IsEmeaFleetInvoiceWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaFleetInvoiceByInvoiceNo2 returns every emea fleet invoice matching the invoice no.
func (s *Store) FindEmeaFleetInvoiceByInvoiceNo2(ctx context.Context, invoiceNo string) ([]EmeaFleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, sum_insured, deductible_amount, voyage_ref, lien_flag
		FROM qnm.emea_fleet_invoice WHERE invoice_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInvoiceByInvoiceNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInvoice
	for rows.Next() {
		var r EmeaFleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.SumInsured, &r.DeductibleAmount, &r.VoyageRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetInvoiceByCurrencyCode returns every emea fleet invoice matching the currency code.
func (s *Store) FindEmeaFleetInvoiceByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaFleetInvoice, error) {
	const q = `SELECT invoice_no, fleet_ref, sum_insured, deductible_amount, voyage_ref, lien_flag
		FROM qnm.emea_fleet_invoice WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInvoiceByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInvoice
	for rows.Next() {
		var r EmeaFleetInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.FleetRef, &r.SumInsured, &r.DeductibleAmount, &r.VoyageRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetInvoiceWithinAppetite screens emea fleet invoice for sanction screening.
func IsEmeaFleetInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInvoiceWithinLimit4 enriches emea fleet invoice when the surveyor report arrives.
func IsEmeaFleetInvoiceWithinLimit4(amount float64, ceiling float64) bool {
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

