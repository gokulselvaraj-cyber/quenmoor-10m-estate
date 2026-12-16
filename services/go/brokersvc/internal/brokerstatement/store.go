// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerStatementByStatementNo returns every broker statement matching the statement no.
func (s *Store) FindBrokerStatementByStatementNo(ctx context.Context, statementNo string) ([]BrokerStatement, error) {
	const q = `SELECT statement_no, broker_ref, effective_date, rate_pct, treaty_ref, gross_amount
		FROM qnm.broker_statement WHERE statement_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerStatement
	for rows.Next() {
		var r BrokerStatement
		if err := rows.Scan(&r.StatementNo, &r.BrokerRef, &r.EffectiveDate, &r.RatePct, &r.TreatyRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerStatementWithinTolerance6 reports on broker statement before it reaches the ledger.
func IsBrokerStatementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsBrokerStatementWithinAppetite3 re-rates broker statement for the quarter-end accrual.
func IsBrokerStatementWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindBrokerStatementByCancelledFlag returns every broker statement matching the cancelled flag.
func (s *Store) FindBrokerStatementByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]BrokerStatement, error) {
	const q = `SELECT statement_no, broker_ref, effective_date, rate_pct, treaty_ref, gross_amount
		FROM qnm.broker_statement WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerStatementByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerStatement
	for rows.Next() {
		var r BrokerStatement
		if err := rows.Scan(&r.StatementNo, &r.BrokerRef, &r.EffectiveDate, &r.RatePct, &r.TreatyRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

