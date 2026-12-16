// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitStatementByStatementNo returns every emea transit statement matching the statement no.
func (s *Store) FindEmeaTransitStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaTransitStatement, error) {
	const q = `SELECT statement_no, transit_ref, port_of_discharge, rate_pct, net_amount, country_code
		FROM qnm.emea_transit_statement WHERE statement_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitStatement
	for rows.Next() {
		var r EmeaTransitStatement
		if err := rows.Scan(&r.StatementNo, &r.TransitRef, &r.PortOfDischarge, &r.RatePct, &r.NetAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitStatementWithinAppetite3 reports on emea transit statement after the broker amends the slip.
func IsEmeaTransitStatementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitStatementWithinAppetite4 reconciles emea transit statement so finance can reconcile.
func IsEmeaTransitStatementWithinAppetite4(amount float64, ceiling float64) bool {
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

