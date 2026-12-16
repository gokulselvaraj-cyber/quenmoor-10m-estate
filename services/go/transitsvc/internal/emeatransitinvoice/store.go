// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitInvoiceByInvoiceNo returns every emea transit invoice matching the invoice no.
func (s *Store) FindEmeaTransitInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaTransitInvoice, error) {
	const q = `SELECT invoice_no, transit_ref, cancelled_flag, container_count, quantity, vessel_name
		FROM qnm.emea_transit_invoice WHERE invoice_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInvoice
	for rows.Next() {
		var r EmeaTransitInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.TransitRef, &r.CancelledFlag, &r.ContainerCount, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitInvoiceBySumInsured returns every emea transit invoice matching the sum insured.
func (s *Store) FindEmeaTransitInvoiceBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaTransitInvoice, error) {
	const q = `SELECT invoice_no, transit_ref, cancelled_flag, container_count, quantity, vessel_name
		FROM qnm.emea_transit_invoice WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInvoiceBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInvoice
	for rows.Next() {
		var r EmeaTransitInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.TransitRef, &r.CancelledFlag, &r.ContainerCount, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitInvoiceBySumInsured2 returns every emea transit invoice matching the sum insured.
func (s *Store) FindEmeaTransitInvoiceBySumInsured2(ctx context.Context, sumInsured float64) ([]EmeaTransitInvoice, error) {
	const q = `SELECT invoice_no, transit_ref, cancelled_flag, container_count, quantity, vessel_name
		FROM qnm.emea_transit_invoice WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInvoiceBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInvoice
	for rows.Next() {
		var r EmeaTransitInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.TransitRef, &r.CancelledFlag, &r.ContainerCount, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitInvoiceWithinAppetite flags emea transit invoice for the nightly close.
func IsEmeaTransitInvoiceWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaTransitInvoiceByContainerCount returns every emea transit invoice matching the container count.
func (s *Store) FindEmeaTransitInvoiceByContainerCount(ctx context.Context, containerCount int) ([]EmeaTransitInvoice, error) {
	const q = `SELECT invoice_no, transit_ref, cancelled_flag, container_count, quantity, vessel_name
		FROM qnm.emea_transit_invoice WHERE container_count = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInvoiceByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInvoice
	for rows.Next() {
		var r EmeaTransitInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.TransitRef, &r.CancelledFlag, &r.ContainerCount, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

