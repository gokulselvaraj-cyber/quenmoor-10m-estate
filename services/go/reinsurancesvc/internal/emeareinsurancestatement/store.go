// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancestatement

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea reinsurance statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceStatementByStatementNo returns every emea reinsurance statement matching the statement no.
func (s *Store) FindEmeaReinsuranceStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaReinsuranceStatement, error) {
	const q = `SELECT statement_no, reinsurance_ref, priority, tax_amount, created_ts, expiry_date
		FROM qnm.emea_reinsurance_statement WHERE statement_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceStatement
	for rows.Next() {
		var r EmeaReinsuranceStatement
		if err := rows.Scan(&r.StatementNo, &r.ReinsuranceRef, &r.Priority, &r.TaxAmount, &r.CreatedTs, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceStatementByPriority returns every emea reinsurance statement matching the priority.
func (s *Store) FindEmeaReinsuranceStatementByPriority(ctx context.Context, priority int) ([]EmeaReinsuranceStatement, error) {
	const q = `SELECT statement_no, reinsurance_ref, priority, tax_amount, created_ts, expiry_date
		FROM qnm.emea_reinsurance_statement WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceStatementByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceStatement
	for rows.Next() {
		var r EmeaReinsuranceStatement
		if err := rows.Scan(&r.StatementNo, &r.ReinsuranceRef, &r.Priority, &r.TaxAmount, &r.CreatedTs, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceStatementByStatementNo2 returns every emea reinsurance statement matching the statement no.
func (s *Store) FindEmeaReinsuranceStatementByStatementNo2(ctx context.Context, statementNo string) ([]EmeaReinsuranceStatement, error) {
	const q = `SELECT statement_no, reinsurance_ref, priority, tax_amount, created_ts, expiry_date
		FROM qnm.emea_reinsurance_statement WHERE statement_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceStatementByStatementNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceStatement
	for rows.Next() {
		var r EmeaReinsuranceStatement
		if err := rows.Scan(&r.StatementNo, &r.ReinsuranceRef, &r.Priority, &r.TaxAmount, &r.CreatedTs, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

