// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagequote

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads storage quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageQuoteByQuoteNo returns every storage quote matching the quote no.
func (s *Store) FindStorageQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]StorageQuote, error) {
	const q = `SELECT quote_no, storage_ref, created_ts, surveyor_ref, approved_flag, broker_ref
		FROM qnm.storage_quote WHERE quote_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []StorageQuote
	for rows.Next() {
		var r StorageQuote
		if err := rows.Scan(&r.QuoteNo, &r.StorageRef, &r.CreatedTs, &r.SurveyorRef, &r.ApprovedFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageQuoteByQuoteNo2 returns every storage quote matching the quote no.
func (s *Store) FindStorageQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]StorageQuote, error) {
	const q = `SELECT quote_no, storage_ref, created_ts, surveyor_ref, approved_flag, broker_ref
		FROM qnm.storage_quote WHERE quote_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageQuote
	for rows.Next() {
		var r StorageQuote
		if err := rows.Scan(&r.QuoteNo, &r.StorageRef, &r.CreatedTs, &r.SurveyorRef, &r.ApprovedFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageQuoteBySurveyorRef returns every storage quote matching the surveyor ref.
func (s *Store) FindStorageQuoteBySurveyorRef(ctx context.Context, surveyorRef string) ([]StorageQuote, error) {
	const q = `SELECT quote_no, storage_ref, created_ts, surveyor_ref, approved_flag, broker_ref
		FROM qnm.storage_quote WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageQuoteBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []StorageQuote
	for rows.Next() {
		var r StorageQuote
		if err := rows.Scan(&r.QuoteNo, &r.StorageRef, &r.CreatedTs, &r.SurveyorRef, &r.ApprovedFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageQuoteByCreatedBy returns every storage quote matching the created by.
func (s *Store) FindStorageQuoteByCreatedBy(ctx context.Context, createdBy string) ([]StorageQuote, error) {
	const q = `SELECT quote_no, storage_ref, created_ts, surveyor_ref, approved_flag, broker_ref
		FROM qnm.storage_quote WHERE created_by = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindStorageQuoteByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []StorageQuote
	for rows.Next() {
		var r StorageQuote
		if err := rows.Scan(&r.QuoteNo, &r.StorageRef, &r.CreatedTs, &r.SurveyorRef, &r.ApprovedFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageQuoteByDeductibleAmount returns every storage quote matching the deductible amount.
func (s *Store) FindStorageQuoteByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]StorageQuote, error) {
	const q = `SELECT quote_no, storage_ref, created_ts, surveyor_ref, approved_flag, broker_ref
		FROM qnm.storage_quote WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageQuoteByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageQuote
	for rows.Next() {
		var r StorageQuote
		if err := rows.Scan(&r.QuoteNo, &r.StorageRef, &r.CreatedTs, &r.SurveyorRef, &r.ApprovedFlag, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

