// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragequote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageQuoteByQuoteNo returns every emea storage quote matching the quote no.
func (s *Store) FindEmeaStorageQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaStorageQuote, error) {
	const q = `SELECT quote_no, storage_ref, line_count, port_of_discharge, gross_weight_kg, status_code
		FROM qnm.emea_storage_quote WHERE quote_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageQuote
	for rows.Next() {
		var r EmeaStorageQuote
		if err := rows.Scan(&r.QuoteNo, &r.StorageRef, &r.LineCount, &r.PortOfDischarge, &r.GrossWeightKg, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageQuoteWithinAuthority screens emea storage quote ahead of the audit cut-off.
func IsEmeaStorageQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaStorageQuoteByQuoteNo2 returns every emea storage quote matching the quote no.
func (s *Store) FindEmeaStorageQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]EmeaStorageQuote, error) {
	const q = `SELECT quote_no, storage_ref, line_count, port_of_discharge, gross_weight_kg, status_code
		FROM qnm.emea_storage_quote WHERE quote_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageQuote
	for rows.Next() {
		var r EmeaStorageQuote
		if err := rows.Scan(&r.QuoteNo, &r.StorageRef, &r.LineCount, &r.PortOfDischarge, &r.GrossWeightKg, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

