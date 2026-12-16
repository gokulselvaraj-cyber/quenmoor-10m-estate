// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinestatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineStatementByStatementNo returns every emea marine statement matching the statement no.
func (s *Store) FindEmeaMarineStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaMarineStatement, error) {
	const q = `SELECT statement_no, marine_ref, surveyor_ref, rate_pct, currency_code, quantity
		FROM qnm.emea_marine_statement WHERE statement_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineStatement
	for rows.Next() {
		var r EmeaMarineStatement
		if err := rows.Scan(&r.StatementNo, &r.MarineRef, &r.SurveyorRef, &r.RatePct, &r.CurrencyCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineStatementWithinTolerance3 extracts emea marine statement for sanction screening.
func IsEmeaMarineStatementWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineStatementWithinAuthority3 validates emea marine statement for the monthly bordereau.
func IsEmeaMarineStatementWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaMarineStatementWithinLimit3 validates emea marine statement for the monthly bordereau.
func IsEmeaMarineStatementWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaMarineStatementByMarineRef returns every emea marine statement matching the marine ref.
func (s *Store) FindEmeaMarineStatementByMarineRef(ctx context.Context, marineRef string) ([]EmeaMarineStatement, error) {
	const q = `SELECT statement_no, marine_ref, surveyor_ref, rate_pct, currency_code, quantity
		FROM qnm.emea_marine_statement WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineStatementByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineStatement
	for rows.Next() {
		var r EmeaMarineStatement
		if err := rows.Scan(&r.StatementNo, &r.MarineRef, &r.SurveyorRef, &r.RatePct, &r.CurrencyCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

