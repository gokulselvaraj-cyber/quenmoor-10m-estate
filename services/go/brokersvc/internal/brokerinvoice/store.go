// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerinvoice

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads broker invoice data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerInvoiceByInvoiceNo returns every broker invoice matching the invoice no.
func (s *Store) FindBrokerInvoiceByInvoiceNo(ctx context.Context, invoiceNo string) ([]BrokerInvoice, error) {
	const q = `SELECT invoice_no, broker_ref, updated_ts, effective_date, priority, currency_code
		FROM qnm.broker_invoice WHERE invoice_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, invoiceNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInvoiceByInvoiceNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerInvoice
	for rows.Next() {
		var r BrokerInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.BrokerRef, &r.UpdatedTs, &r.EffectiveDate, &r.Priority, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerInvoiceByLienFlag returns every broker invoice matching the lien flag.
func (s *Store) FindBrokerInvoiceByLienFlag(ctx context.Context, lienFlag bool) ([]BrokerInvoice, error) {
	const q = `SELECT invoice_no, broker_ref, updated_ts, effective_date, priority, currency_code
		FROM qnm.broker_invoice WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInvoiceByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerInvoice
	for rows.Next() {
		var r BrokerInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.BrokerRef, &r.UpdatedTs, &r.EffectiveDate, &r.Priority, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerInvoiceByPriority returns every broker invoice matching the priority.
func (s *Store) FindBrokerInvoiceByPriority(ctx context.Context, priority int) ([]BrokerInvoice, error) {
	const q = `SELECT invoice_no, broker_ref, updated_ts, effective_date, priority, currency_code
		FROM qnm.broker_invoice WHERE priority = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInvoiceByPriority: %w", err)
	}
	defer rows.Close()
	var out []BrokerInvoice
	for rows.Next() {
		var r BrokerInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.BrokerRef, &r.UpdatedTs, &r.EffectiveDate, &r.Priority, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerInvoiceByApprovedFlag returns every broker invoice matching the approved flag.
func (s *Store) FindBrokerInvoiceByApprovedFlag(ctx context.Context, approvedFlag bool) ([]BrokerInvoice, error) {
	const q = `SELECT invoice_no, broker_ref, updated_ts, effective_date, priority, currency_code
		FROM qnm.broker_invoice WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInvoiceByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerInvoice
	for rows.Next() {
		var r BrokerInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.BrokerRef, &r.UpdatedTs, &r.EffectiveDate, &r.Priority, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerInvoiceByApprovedFlag2 returns every broker invoice matching the approved flag.
func (s *Store) FindBrokerInvoiceByApprovedFlag2(ctx context.Context, approvedFlag bool) ([]BrokerInvoice, error) {
	const q = `SELECT invoice_no, broker_ref, updated_ts, effective_date, priority, currency_code
		FROM qnm.broker_invoice WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInvoiceByApprovedFlag2: %w", err)
	}
	defer rows.Close()
	var out []BrokerInvoice
	for rows.Next() {
		var r BrokerInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.BrokerRef, &r.UpdatedTs, &r.EffectiveDate, &r.Priority, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerInvoiceByCountryCode returns every broker invoice matching the country code.
func (s *Store) FindBrokerInvoiceByCountryCode(ctx context.Context, countryCode string) ([]BrokerInvoice, error) {
	const q = `SELECT invoice_no, broker_ref, updated_ts, effective_date, priority, currency_code
		FROM qnm.broker_invoice WHERE country_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInvoiceByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerInvoice
	for rows.Next() {
		var r BrokerInvoice
		if err := rows.Scan(&r.InvoiceNo, &r.BrokerRef, &r.UpdatedTs, &r.EffectiveDate, &r.Priority, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

