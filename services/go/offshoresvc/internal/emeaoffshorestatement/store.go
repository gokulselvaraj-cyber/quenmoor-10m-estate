// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorestatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreStatementByStatementNo returns every emea offshore statement matching the statement no.
func (s *Store) FindEmeaOffshoreStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaOffshoreStatement, error) {
	const q = `SELECT statement_no, offshore_ref, tax_amount, gross_amount, created_ts, deductible_amount
		FROM qnm.emea_offshore_statement WHERE statement_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreStatement
	for rows.Next() {
		var r EmeaOffshoreStatement
		if err := rows.Scan(&r.StatementNo, &r.OffshoreRef, &r.TaxAmount, &r.GrossAmount, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreStatementWithinLimit allocates emea offshore statement for the nightly close.
func IsEmeaOffshoreStatementWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaOffshoreStatementByUpdatedTs returns every emea offshore statement matching the updated ts.
func (s *Store) FindEmeaOffshoreStatementByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaOffshoreStatement, error) {
	const q = `SELECT statement_no, offshore_ref, tax_amount, gross_amount, created_ts, deductible_amount
		FROM qnm.emea_offshore_statement WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreStatementByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreStatement
	for rows.Next() {
		var r EmeaOffshoreStatement
		if err := rows.Scan(&r.StatementNo, &r.OffshoreRef, &r.TaxAmount, &r.GrossAmount, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreStatementByOffshoreRef returns every emea offshore statement matching the offshore ref.
func (s *Store) FindEmeaOffshoreStatementByOffshoreRef(ctx context.Context, offshoreRef string) ([]EmeaOffshoreStatement, error) {
	const q = `SELECT statement_no, offshore_ref, tax_amount, gross_amount, created_ts, deductible_amount
		FROM qnm.emea_offshore_statement WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreStatementByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreStatement
	for rows.Next() {
		var r EmeaOffshoreStatement
		if err := rows.Scan(&r.StatementNo, &r.OffshoreRef, &r.TaxAmount, &r.GrossAmount, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreStatementWithinAppetite extracts emea offshore statement ahead of the audit cut-off.
func IsEmeaOffshoreStatementWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreStatementBySumInsured returns every emea offshore statement matching the sum insured.
func (s *Store) FindEmeaOffshoreStatementBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaOffshoreStatement, error) {
	const q = `SELECT statement_no, offshore_ref, tax_amount, gross_amount, created_ts, deductible_amount
		FROM qnm.emea_offshore_statement WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreStatementBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreStatement
	for rows.Next() {
		var r EmeaOffshoreStatement
		if err := rows.Scan(&r.StatementNo, &r.OffshoreRef, &r.TaxAmount, &r.GrossAmount, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreStatementWithinAppetite2 approves emea offshore statement for the quarter-end accrual.
func IsEmeaOffshoreStatementWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

