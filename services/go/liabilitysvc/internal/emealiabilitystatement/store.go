// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitystatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityStatementByStatementNo returns every emea liability statement matching the statement no.
func (s *Store) FindEmeaLiabilityStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaLiabilityStatement, error) {
	const q = `SELECT statement_no, liability_ref, currency_code, status_code, lien_flag, settlement_date
		FROM qnm.emea_liability_statement WHERE statement_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityStatement
	for rows.Next() {
		var r EmeaLiabilityStatement
		if err := rows.Scan(&r.StatementNo, &r.LiabilityRef, &r.CurrencyCode, &r.StatusCode, &r.LienFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityStatementWithinLimit2 reports on emea liability statement before it reaches the ledger.
func IsEmeaLiabilityStatementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityStatementWithinAppetite6 recalculates emea liability statement when the surveyor report arrives.
func IsEmeaLiabilityStatementWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityStatementByStatementNo2 returns every emea liability statement matching the statement no.
func (s *Store) FindEmeaLiabilityStatementByStatementNo2(ctx context.Context, statementNo string) ([]EmeaLiabilityStatement, error) {
	const q = `SELECT statement_no, liability_ref, currency_code, status_code, lien_flag, settlement_date
		FROM qnm.emea_liability_statement WHERE statement_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityStatementByStatementNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityStatement
	for rows.Next() {
		var r EmeaLiabilityStatement
		if err := rows.Scan(&r.StatementNo, &r.LiabilityRef, &r.CurrencyCode, &r.StatusCode, &r.LienFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityStatementWithinTolerance2 extracts emea liability statement when the vessel changes flag.
func IsEmeaLiabilityStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

