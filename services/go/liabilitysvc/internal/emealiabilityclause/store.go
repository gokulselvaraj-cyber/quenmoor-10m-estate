// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityclause

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea liability clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityClauseByClauseNo returns every emea liability clause matching the clause no.
func (s *Store) FindEmeaLiabilityClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaLiabilityClause, error) {
	const q = `SELECT clause_no, liability_ref, sum_insured, currency_code, gross_amount, tax_amount
		FROM qnm.emea_liability_clause WHERE clause_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityClause
	for rows.Next() {
		var r EmeaLiabilityClause
		if err := rows.Scan(&r.ClauseNo, &r.LiabilityRef, &r.SumInsured, &r.CurrencyCode, &r.GrossAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityClauseByNetAmount returns every emea liability clause matching the net amount.
func (s *Store) FindEmeaLiabilityClauseByNetAmount(ctx context.Context, netAmount float64) ([]EmeaLiabilityClause, error) {
	const q = `SELECT clause_no, liability_ref, sum_insured, currency_code, gross_amount, tax_amount
		FROM qnm.emea_liability_clause WHERE net_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityClauseByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityClause
	for rows.Next() {
		var r EmeaLiabilityClause
		if err := rows.Scan(&r.ClauseNo, &r.LiabilityRef, &r.SumInsured, &r.CurrencyCode, &r.GrossAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityClauseByCurrencyCode returns every emea liability clause matching the currency code.
func (s *Store) FindEmeaLiabilityClauseByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaLiabilityClause, error) {
	const q = `SELECT clause_no, liability_ref, sum_insured, currency_code, gross_amount, tax_amount
		FROM qnm.emea_liability_clause WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityClauseByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityClause
	for rows.Next() {
		var r EmeaLiabilityClause
		if err := rows.Scan(&r.ClauseNo, &r.LiabilityRef, &r.SumInsured, &r.CurrencyCode, &r.GrossAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityClauseByCreatedTs returns every emea liability clause matching the created ts.
func (s *Store) FindEmeaLiabilityClauseByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaLiabilityClause, error) {
	const q = `SELECT clause_no, liability_ref, sum_insured, currency_code, gross_amount, tax_amount
		FROM qnm.emea_liability_clause WHERE created_ts = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityClauseByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityClause
	for rows.Next() {
		var r EmeaLiabilityClause
		if err := rows.Scan(&r.ClauseNo, &r.LiabilityRef, &r.SumInsured, &r.CurrencyCode, &r.GrossAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

