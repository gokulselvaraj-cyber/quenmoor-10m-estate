// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandclause

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads inland clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandClauseByClauseNo returns every inland clause matching the clause no.
func (s *Store) FindInlandClauseByClauseNo(ctx context.Context, clauseNo string) ([]InlandClause, error) {
	const q = `SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount
		FROM qnm.inland_clause WHERE clause_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []InlandClause
	for rows.Next() {
		var r InlandClause
		if err := rows.Scan(&r.ClauseNo, &r.InlandRef, &r.ExpiryDate, &r.ApprovedFlag, &r.CancelledFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandClauseByTaxAmount returns every inland clause matching the tax amount.
func (s *Store) FindInlandClauseByTaxAmount(ctx context.Context, taxAmount float64) ([]InlandClause, error) {
	const q = `SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount
		FROM qnm.inland_clause WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandClauseByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandClause
	for rows.Next() {
		var r InlandClause
		if err := rows.Scan(&r.ClauseNo, &r.InlandRef, &r.ExpiryDate, &r.ApprovedFlag, &r.CancelledFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandClauseByPortOfDischarge returns every inland clause matching the port of discharge.
func (s *Store) FindInlandClauseByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]InlandClause, error) {
	const q = `SELECT clause_no, inland_ref, expiry_date, approved_flag, cancelled_flag, tax_amount
		FROM qnm.inland_clause WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindInlandClauseByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []InlandClause
	for rows.Next() {
		var r InlandClause
		if err := rows.Scan(&r.ClauseNo, &r.InlandRef, &r.ExpiryDate, &r.ApprovedFlag, &r.CancelledFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

