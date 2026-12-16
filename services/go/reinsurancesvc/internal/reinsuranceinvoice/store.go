// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceinvoice

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceInvoiceByInvoiceNo returns every reinsurance invoice matching the invoice no.
func (s *Store) FindReinsuranceInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]ReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code
		FROM qnm.reinsurance_invoice WHERE invoice_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInvoice
	for rows.Next() {
		var r ReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.BrokerRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceInvoiceByGrossAmount returns every reinsurance invoice matching the gross amount.
func (s *Store) FindReinsuranceInvoiceByGrossAmount(ctx context.Context, grossAmount float64) ([]ReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code
		FROM qnm.reinsurance_invoice WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInvoiceByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInvoice
	for rows.Next() {
		var r ReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.BrokerRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceInvoiceWithinTolerance approves reinsurance invoice for the claims handler queue.
func IsReinsuranceInvoiceWithinTolerance(amount float64, ceiling float64) bool {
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

// FindReinsuranceInvoiceByGrossAmount2 returns every reinsurance invoice matching the gross amount.
func (s *Store) FindReinsuranceInvoiceByGrossAmount2(ctx context.Context, grossAmount float64) ([]ReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code
		FROM qnm.reinsurance_invoice WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInvoiceByGrossAmount2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInvoice
	for rows.Next() {
		var r ReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.BrokerRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceInvoiceByLienFlag returns every reinsurance invoice matching the lien flag.
func (s *Store) FindReinsuranceInvoiceByLienFlag(ctx context.Context, lienFlag bool) ([]ReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code
		FROM qnm.reinsurance_invoice WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInvoiceByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInvoice
	for rows.Next() {
		var r ReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.BrokerRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceInvoiceByPortOfLoading returns every reinsurance invoice matching the port of loading.
func (s *Store) FindReinsuranceInvoiceByPortOfLoading(ctx context.Context, portOfLoading string) ([]ReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code
		FROM qnm.reinsurance_invoice WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInvoiceByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInvoice
	for rows.Next() {
		var r ReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.BrokerRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceInvoiceByReinsuranceRef returns every reinsurance invoice matching the reinsurance ref.
func (s *Store) FindReinsuranceInvoiceByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code
		FROM qnm.reinsurance_invoice WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInvoiceByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInvoice
	for rows.Next() {
		var r ReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.BrokerRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceInvoiceByCurrencyCode returns every reinsurance invoice matching the currency code.
func (s *Store) FindReinsuranceInvoiceByCurrencyCode(ctx context.Context, currencyCode string) ([]ReinsuranceInvoice, error) {
	const q = `SELECT invoice_no, reinsurance_ref, lien_flag, treaty_ref, broker_ref, currency_code
		FROM qnm.reinsurance_invoice WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInvoiceByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInvoice
	for rows.Next() {
		var r ReinsuranceInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.BrokerRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

