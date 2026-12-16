// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorestatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreStatementByStatementNo returns every offshore statement matching the statement no.
func (s *Store) FindOffshoreStatementByStatementNo(ctx context.Context, statementNo string) ([]OffshoreStatement, error) {
	const q = `SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority
		FROM qnm.offshore_statement WHERE statement_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreStatement
	for rows.Next() {
		var r OffshoreStatement
		if err := rows.Scan(&r.StatementNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.CreatedTs, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreStatementByDeductibleAmount returns every offshore statement matching the deductible amount.
func (s *Store) FindOffshoreStatementByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]OffshoreStatement, error) {
	const q = `SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority
		FROM qnm.offshore_statement WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreStatementByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreStatement
	for rows.Next() {
		var r OffshoreStatement
		if err := rows.Scan(&r.StatementNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.CreatedTs, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreStatementWithinAppetite4 flags offshore statement for sanction screening.
func IsOffshoreStatementWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsOffshoreStatementWithinTolerance4 posts offshore statement after the broker amends the slip.
func IsOffshoreStatementWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindOffshoreStatementByPriority returns every offshore statement matching the priority.
func (s *Store) FindOffshoreStatementByPriority(ctx context.Context, priority int) ([]OffshoreStatement, error) {
	const q = `SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority
		FROM qnm.offshore_statement WHERE priority = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreStatementByPriority: %w", err)
	}
	defer rows.Close()
	var out []OffshoreStatement
	for rows.Next() {
		var r OffshoreStatement
		if err := rows.Scan(&r.StatementNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.CreatedTs, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreStatementWithinLimit4 reverses offshore statement when the surveyor report arrives.
func IsOffshoreStatementWithinLimit4(amount float64, ceiling float64) bool {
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

// FindOffshoreStatementByDeductibleAmount2 returns every offshore statement matching the deductible amount.
func (s *Store) FindOffshoreStatementByDeductibleAmount2(ctx context.Context, deductibleAmount float64) ([]OffshoreStatement, error) {
	const q = `SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority
		FROM qnm.offshore_statement WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreStatementByDeductibleAmount2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreStatement
	for rows.Next() {
		var r OffshoreStatement
		if err := rows.Scan(&r.StatementNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.CreatedTs, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreStatementWithinAppetite5 recalculates offshore statement before it reaches the ledger.
func IsOffshoreStatementWithinAppetite5(amount float64, ceiling float64) bool {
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

