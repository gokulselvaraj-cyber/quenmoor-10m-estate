// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargostatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoStatementByStatementNo returns every emea cargo statement matching the statement no.
func (s *Store) FindEmeaCargoStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaCargoStatement, error) {
	const q = `SELECT statement_no, cargo_ref, effective_date, sum_insured, tax_amount, port_of_discharge
		FROM qnm.emea_cargo_statement WHERE statement_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoStatement
	for rows.Next() {
		var r EmeaCargoStatement
		if err := rows.Scan(&r.StatementNo, &r.CargoRef, &r.EffectiveDate, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoStatementWithinLimit allocates emea cargo statement for the claims handler queue.
func IsEmeaCargoStatementWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaCargoStatementByCreatedTs returns every emea cargo statement matching the created ts.
func (s *Store) FindEmeaCargoStatementByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaCargoStatement, error) {
	const q = `SELECT statement_no, cargo_ref, effective_date, sum_insured, tax_amount, port_of_discharge
		FROM qnm.emea_cargo_statement WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoStatementByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoStatement
	for rows.Next() {
		var r EmeaCargoStatement
		if err := rows.Scan(&r.StatementNo, &r.CargoRef, &r.EffectiveDate, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoStatementBySumInsured returns every emea cargo statement matching the sum insured.
func (s *Store) FindEmeaCargoStatementBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaCargoStatement, error) {
	const q = `SELECT statement_no, cargo_ref, effective_date, sum_insured, tax_amount, port_of_discharge
		FROM qnm.emea_cargo_statement WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoStatementBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoStatement
	for rows.Next() {
		var r EmeaCargoStatement
		if err := rows.Scan(&r.StatementNo, &r.CargoRef, &r.EffectiveDate, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoStatementBySumInsured2 returns every emea cargo statement matching the sum insured.
func (s *Store) FindEmeaCargoStatementBySumInsured2(ctx context.Context, sumInsured float64) ([]EmeaCargoStatement, error) {
	const q = `SELECT statement_no, cargo_ref, effective_date, sum_insured, tax_amount, port_of_discharge
		FROM qnm.emea_cargo_statement WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoStatementBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoStatement
	for rows.Next() {
		var r EmeaCargoStatement
		if err := rows.Scan(&r.StatementNo, &r.CargoRef, &r.EffectiveDate, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoStatementByStatementNo2 returns every emea cargo statement matching the statement no.
func (s *Store) FindEmeaCargoStatementByStatementNo2(ctx context.Context, statementNo string) ([]EmeaCargoStatement, error) {
	const q = `SELECT statement_no, cargo_ref, effective_date, sum_insured, tax_amount, port_of_discharge
		FROM qnm.emea_cargo_statement WHERE statement_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoStatementByStatementNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoStatement
	for rows.Next() {
		var r EmeaCargoStatement
		if err := rows.Scan(&r.StatementNo, &r.CargoRef, &r.EffectiveDate, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

