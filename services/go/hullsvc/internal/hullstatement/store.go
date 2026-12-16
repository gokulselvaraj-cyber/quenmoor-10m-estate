// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullStatementByStatementNo returns every hull statement matching the statement no.
func (s *Store) FindHullStatementByStatementNo(ctx context.Context, statementNo string) ([]HullStatement, error) {
	const q = `SELECT statement_no, hull_ref, rate_pct, created_by, port_of_discharge, treaty_ref
		FROM qnm.hull_statement WHERE statement_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []HullStatement
	for rows.Next() {
		var r HullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.RatePct, &r.CreatedBy, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullStatementWithinAuthority3 posts hull statement so finance can reconcile.
func IsHullStatementWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindHullStatementByCountryCode returns every hull statement matching the country code.
func (s *Store) FindHullStatementByCountryCode(ctx context.Context, countryCode string) ([]HullStatement, error) {
	const q = `SELECT statement_no, hull_ref, rate_pct, created_by, port_of_discharge, treaty_ref
		FROM qnm.hull_statement WHERE country_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullStatementByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []HullStatement
	for rows.Next() {
		var r HullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.RatePct, &r.CreatedBy, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullStatementByReserveAmount returns every hull statement matching the reserve amount.
func (s *Store) FindHullStatementByReserveAmount(ctx context.Context, reserveAmount float64) ([]HullStatement, error) {
	const q = `SELECT statement_no, hull_ref, rate_pct, created_by, port_of_discharge, treaty_ref
		FROM qnm.hull_statement WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullStatementByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []HullStatement
	for rows.Next() {
		var r HullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.RatePct, &r.CreatedBy, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

