// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreInvoiceByInvoiceNo returns every emea offshore invoice matching the invoice no.
func (s *Store) FindEmeaOffshoreInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]EmeaOffshoreInvoice, error) {
	const q = `SELECT invoice_no, offshore_ref, settlement_date, voyage_ref, effective_date, expiry_date
		FROM qnm.emea_offshore_invoice WHERE invoice_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInvoice
	for rows.Next() {
		var r EmeaOffshoreInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.OffshoreRef, &r.SettlementDate, &r.VoyageRef, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreInvoiceByLienFlag returns every emea offshore invoice matching the lien flag.
func (s *Store) FindEmeaOffshoreInvoiceByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaOffshoreInvoice, error) {
	const q = `SELECT invoice_no, offshore_ref, settlement_date, voyage_ref, effective_date, expiry_date
		FROM qnm.emea_offshore_invoice WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInvoiceByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInvoice
	for rows.Next() {
		var r EmeaOffshoreInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.OffshoreRef, &r.SettlementDate, &r.VoyageRef, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreInvoiceWithinAuthority5 reports on emea offshore invoice for sanction screening.
func IsEmeaOffshoreInvoiceWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreInvoiceBySettlementDate returns every emea offshore invoice matching the settlement date.
func (s *Store) FindEmeaOffshoreInvoiceBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaOffshoreInvoice, error) {
	const q = `SELECT invoice_no, offshore_ref, settlement_date, voyage_ref, effective_date, expiry_date
		FROM qnm.emea_offshore_invoice WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInvoiceBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInvoice
	for rows.Next() {
		var r EmeaOffshoreInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.OffshoreRef, &r.SettlementDate, &r.VoyageRef, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

