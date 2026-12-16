// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragequote

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac storage quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageQuoteByQuoteNo returns every apac storage quote matching the quote no.
func (s *Store) FindApacStorageQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]ApacStorageQuote, error) {
	const q = `SELECT quote_no, storage_ref, cargo_class, cancelled_flag, gross_amount, created_by
		FROM qnm.apac_storage_quote WHERE quote_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageQuote
	for rows.Next() {
		var r ApacStorageQuote
		if err := rows.Scan(&r.QuoteNo, &r.StorageRef, &r.CargoClass, &r.CancelledFlag, &r.GrossAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageQuoteByTaxAmount returns every apac storage quote matching the tax amount.
func (s *Store) FindApacStorageQuoteByTaxAmount(ctx context.Context, taxAmount float64) ([]ApacStorageQuote, error) {
	const q = `SELECT quote_no, storage_ref, cargo_class, cancelled_flag, gross_amount, created_by
		FROM qnm.apac_storage_quote WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageQuoteByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageQuote
	for rows.Next() {
		var r ApacStorageQuote
		if err := rows.Scan(&r.QuoteNo, &r.StorageRef, &r.CargoClass, &r.CancelledFlag, &r.GrossAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageQuoteByCurrencyCode returns every apac storage quote matching the currency code.
func (s *Store) FindApacStorageQuoteByCurrencyCode(ctx context.Context, currencyCode string) ([]ApacStorageQuote, error) {
	const q = `SELECT quote_no, storage_ref, cargo_class, cancelled_flag, gross_amount, created_by
		FROM qnm.apac_storage_quote WHERE currency_code = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageQuoteByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageQuote
	for rows.Next() {
		var r ApacStorageQuote
		if err := rows.Scan(&r.QuoteNo, &r.StorageRef, &r.CargoClass, &r.CancelledFlag, &r.GrossAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

