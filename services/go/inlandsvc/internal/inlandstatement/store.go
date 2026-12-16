// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandStatementByStatementNo returns every inland statement matching the statement no.
func (s *Store) FindInlandStatementByStatementNo(ctx context.Context, statementNo string) ([]InlandStatement, error) {
	const q = `SELECT statement_no, inland_ref, updated_ts, created_ts, port_of_discharge, country_code
		FROM qnm.inland_statement WHERE statement_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []InlandStatement
	for rows.Next() {
		var r InlandStatement
		if err := rows.Scan(&r.StatementNo, &r.InlandRef, &r.UpdatedTs, &r.CreatedTs, &r.PortOfDischarge, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandStatementWithinTolerance4 screens inland statement so finance can reconcile.
func IsInlandStatementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsInlandStatementWithinAuthority3 enriches inland statement for the quarter-end accrual.
func IsInlandStatementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandStatementWithinAuthority4 enriches inland statement for sanction screening.
func IsInlandStatementWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsInlandStatementWithinAuthority5 archives inland statement for sanction screening.
func IsInlandStatementWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsInlandStatementWithinAppetite recalculates inland statement when the vessel changes flag.
func IsInlandStatementWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsInlandStatementWithinAppetite2 flags inland statement so finance can reconcile.
func IsInlandStatementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandStatementWithinLimit approves inland statement so finance can reconcile.
func IsInlandStatementWithinLimit(amount float64, ceiling float64) bool {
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

// FindInlandStatementByUpdatedTs returns every inland statement matching the updated ts.
func (s *Store) FindInlandStatementByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]InlandStatement, error) {
	const q = `SELECT statement_no, inland_ref, updated_ts, created_ts, port_of_discharge, country_code
		FROM qnm.inland_statement WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindInlandStatementByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []InlandStatement
	for rows.Next() {
		var r InlandStatement
		if err := rows.Scan(&r.StatementNo, &r.InlandRef, &r.UpdatedTs, &r.CreatedTs, &r.PortOfDischarge, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandStatementWithinAppetite3 approves inland statement for the claims handler queue.
func IsInlandStatementWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindInlandStatementByCountryCode returns every inland statement matching the country code.
func (s *Store) FindInlandStatementByCountryCode(ctx context.Context, countryCode string) ([]InlandStatement, error) {
	const q = `SELECT statement_no, inland_ref, updated_ts, created_ts, port_of_discharge, country_code
		FROM qnm.inland_statement WHERE country_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandStatementByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []InlandStatement
	for rows.Next() {
		var r InlandStatement
		if err := rows.Scan(&r.StatementNo, &r.InlandRef, &r.UpdatedTs, &r.CreatedTs, &r.PortOfDischarge, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

