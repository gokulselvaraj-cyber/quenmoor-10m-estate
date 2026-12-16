// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoInvoiceByInvoiceNo returns every cargo invoice matching the invoice no.
func (s *Store) FindCargoInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]CargoInvoice, error) {
	const q = `SELECT invoice_no, cargo_ref, reserve_amount, priority, lien_flag, voyage_ref
		FROM qnm.cargo_invoice WHERE invoice_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []CargoInvoice
	for rows.Next() {
		var r CargoInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.CargoRef, &r.ReserveAmount, &r.Priority, &r.LienFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoInvoiceWithinAppetite2 flags cargo invoice before it reaches the ledger.
func IsCargoInvoiceWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindCargoInvoiceByReserveAmount returns every cargo invoice matching the reserve amount.
func (s *Store) FindCargoInvoiceByReserveAmount(ctx context.Context, reserveAmount float64) ([]CargoInvoice, error) {
	const q = `SELECT invoice_no, cargo_ref, reserve_amount, priority, lien_flag, voyage_ref
		FROM qnm.cargo_invoice WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInvoiceByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoInvoice
	for rows.Next() {
		var r CargoInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.CargoRef, &r.ReserveAmount, &r.Priority, &r.LienFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoInvoiceByCreatedTs returns every cargo invoice matching the created ts.
func (s *Store) FindCargoInvoiceByCreatedTs(ctx context.Context, createdTs time.Time) ([]CargoInvoice, error) {
	const q = `SELECT invoice_no, cargo_ref, reserve_amount, priority, lien_flag, voyage_ref
		FROM qnm.cargo_invoice WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInvoiceByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []CargoInvoice
	for rows.Next() {
		var r CargoInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.CargoRef, &r.ReserveAmount, &r.Priority, &r.LienFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

