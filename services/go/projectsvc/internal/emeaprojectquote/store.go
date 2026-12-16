// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectquote

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea project quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectQuoteByQuoteNo returns every emea project quote matching the quote no.
func (s *Store) FindEmeaProjectQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, created_by, priority, currency_code, cargo_class
		FROM qnm.emea_project_quote WHERE quote_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectQuote
	for rows.Next() {
		var r EmeaProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.CreatedBy, &r.Priority, &r.CurrencyCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectQuoteByQuoteNo2 returns every emea project quote matching the quote no.
func (s *Store) FindEmeaProjectQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]EmeaProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, created_by, priority, currency_code, cargo_class
		FROM qnm.emea_project_quote WHERE quote_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectQuote
	for rows.Next() {
		var r EmeaProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.CreatedBy, &r.Priority, &r.CurrencyCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectQuoteBySurveyorRef returns every emea project quote matching the surveyor ref.
func (s *Store) FindEmeaProjectQuoteBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, created_by, priority, currency_code, cargo_class
		FROM qnm.emea_project_quote WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectQuoteBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectQuote
	for rows.Next() {
		var r EmeaProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.CreatedBy, &r.Priority, &r.CurrencyCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectQuoteByPriority returns every emea project quote matching the priority.
func (s *Store) FindEmeaProjectQuoteByPriority(ctx context.Context, priority int) ([]EmeaProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, created_by, priority, currency_code, cargo_class
		FROM qnm.emea_project_quote WHERE priority = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectQuoteByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectQuote
	for rows.Next() {
		var r EmeaProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.CreatedBy, &r.Priority, &r.CurrencyCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectQuoteBySumInsured returns every emea project quote matching the sum insured.
func (s *Store) FindEmeaProjectQuoteBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, created_by, priority, currency_code, cargo_class
		FROM qnm.emea_project_quote WHERE sum_insured = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectQuoteBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectQuote
	for rows.Next() {
		var r EmeaProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.CreatedBy, &r.Priority, &r.CurrencyCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectQuoteByCreatedBy returns every emea project quote matching the created by.
func (s *Store) FindEmeaProjectQuoteByCreatedBy(ctx context.Context, createdBy string) ([]EmeaProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, created_by, priority, currency_code, cargo_class
		FROM qnm.emea_project_quote WHERE created_by = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectQuoteByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectQuote
	for rows.Next() {
		var r EmeaProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.CreatedBy, &r.Priority, &r.CurrencyCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

