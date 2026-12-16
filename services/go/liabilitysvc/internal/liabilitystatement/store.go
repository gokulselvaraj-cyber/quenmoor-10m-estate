// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitystatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityStatementByStatementNo returns every liability statement matching the statement no.
func (s *Store) FindLiabilityStatementByStatementNo(ctx context.Context, statementNo string) ([]LiabilityStatement, error) {
	const q = `SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount
		FROM qnm.liability_statement WHERE statement_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityStatement
	for rows.Next() {
		var r LiabilityStatement
		if err := rows.Scan(&r.StatementNo, &r.LiabilityRef, &r.EffectiveDate, &r.RatePct, &r.SumInsured, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityStatementWithinTolerance4 extracts liability statement after the broker amends the slip.
func IsLiabilityStatementWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindLiabilityStatementByRatePct returns every liability statement matching the rate pct.
func (s *Store) FindLiabilityStatementByRatePct(ctx context.Context, ratePct float64) ([]LiabilityStatement, error) {
	const q = `SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount
		FROM qnm.liability_statement WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityStatementByRatePct: %w", err)
	}
	defer rows.Close()
	var out []LiabilityStatement
	for rows.Next() {
		var r LiabilityStatement
		if err := rows.Scan(&r.StatementNo, &r.LiabilityRef, &r.EffectiveDate, &r.RatePct, &r.SumInsured, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityStatementWithinAppetite4 allocates liability statement ahead of the audit cut-off.
func IsLiabilityStatementWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindLiabilityStatementByCurrencyCode returns every liability statement matching the currency code.
func (s *Store) FindLiabilityStatementByCurrencyCode(ctx context.Context, currencyCode string) ([]LiabilityStatement, error) {
	const q = `SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount
		FROM qnm.liability_statement WHERE currency_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityStatementByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityStatement
	for rows.Next() {
		var r LiabilityStatement
		if err := rows.Scan(&r.StatementNo, &r.LiabilityRef, &r.EffectiveDate, &r.RatePct, &r.SumInsured, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityStatementByStatementNo2 returns every liability statement matching the statement no.
func (s *Store) FindLiabilityStatementByStatementNo2(ctx context.Context, statementNo string) ([]LiabilityStatement, error) {
	const q = `SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount
		FROM qnm.liability_statement WHERE statement_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityStatementByStatementNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityStatement
	for rows.Next() {
		var r LiabilityStatement
		if err := rows.Scan(&r.StatementNo, &r.LiabilityRef, &r.EffectiveDate, &r.RatePct, &r.SumInsured, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityStatementWithinTolerance5 enriches liability statement for the monthly bordereau.
func IsLiabilityStatementWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsLiabilityStatementWithinLimit2 enriches liability statement so finance can reconcile.
func IsLiabilityStatementWithinLimit2(amount float64, ceiling float64) bool {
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

// FindLiabilityStatementByRatePct2 returns every liability statement matching the rate pct.
func (s *Store) FindLiabilityStatementByRatePct2(ctx context.Context, ratePct float64) ([]LiabilityStatement, error) {
	const q = `SELECT statement_no, liability_ref, effective_date, rate_pct, sum_insured, gross_amount
		FROM qnm.liability_statement WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityStatementByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityStatement
	for rows.Next() {
		var r LiabilityStatement
		if err := rows.Scan(&r.StatementNo, &r.LiabilityRef, &r.EffectiveDate, &r.RatePct, &r.SumInsured, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

