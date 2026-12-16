// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullInvoiceByInvoiceNo returns every emea hull invoice matching the invoice no.
func (s *Store) FindEmeaHullInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaHullInvoice, error) {
	const q = `SELECT invoice_no, hull_ref, surveyor_ref, voyage_ref, treaty_ref, port_of_loading
		FROM qnm.emea_hull_invoice WHERE invoice_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInvoice
	for rows.Next() {
		var r EmeaHullInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.HullRef, &r.SurveyorRef, &r.VoyageRef, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullInvoiceByPortOfLoading returns every emea hull invoice matching the port of loading.
func (s *Store) FindEmeaHullInvoiceByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaHullInvoice, error) {
	const q = `SELECT invoice_no, hull_ref, surveyor_ref, voyage_ref, treaty_ref, port_of_loading
		FROM qnm.emea_hull_invoice WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInvoiceByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInvoice
	for rows.Next() {
		var r EmeaHullInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.HullRef, &r.SurveyorRef, &r.VoyageRef, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullInvoiceWithinAuthority2 enriches emea hull invoice for the claims handler queue.
func IsEmeaHullInvoiceWithinAuthority2(amount float64, ceiling float64) bool {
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

