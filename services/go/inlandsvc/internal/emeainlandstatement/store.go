// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandStatementByStatementNo returns every emea inland statement matching the statement no.
func (s *Store) FindEmeaInlandStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaInlandStatement, error) {
	const q = `SELECT statement_no, inland_ref, peril_code, effective_date, cancelled_flag, priority
		FROM qnm.emea_inland_statement WHERE statement_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandStatement
	for rows.Next() {
		var r EmeaInlandStatement
		if err := rows.Scan(&r.StatementNo, &r.InlandRef, &r.PerilCode, &r.EffectiveDate, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandStatementByPriority returns every emea inland statement matching the priority.
func (s *Store) FindEmeaInlandStatementByPriority(ctx context.Context, priority int) ([]EmeaInlandStatement, error) {
	const q = `SELECT statement_no, inland_ref, peril_code, effective_date, cancelled_flag, priority
		FROM qnm.emea_inland_statement WHERE priority = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandStatementByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandStatement
	for rows.Next() {
		var r EmeaInlandStatement
		if err := rows.Scan(&r.StatementNo, &r.InlandRef, &r.PerilCode, &r.EffectiveDate, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandStatementWithinAppetite5 screens emea inland statement for the claims handler queue.
func IsEmeaInlandStatementWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandStatementWithinTolerance3 flags emea inland statement once the treaty year rolls over.
func IsEmeaInlandStatementWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaInlandStatementWithinLimit4 loads emea inland statement before it reaches the ledger.
func IsEmeaInlandStatementWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaInlandStatementWithinAppetite6 recalculates emea inland statement for sanction screening.
func IsEmeaInlandStatementWithinAppetite6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaInlandStatementWithinLimit5 posts emea inland statement when the surveyor report arrives.
func IsEmeaInlandStatementWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

