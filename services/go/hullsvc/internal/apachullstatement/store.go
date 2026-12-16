// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac hull statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullStatementByStatementNo returns every apac hull statement matching the statement no.
func (s *Store) FindApacHullStatementByStatementNo(ctx context.Context, statementNo string) ([]ApacHullStatement, error) {
	const q = `SELECT statement_no, hull_ref, created_by, quantity, container_count, line_count
		FROM qnm.apac_hull_statement WHERE statement_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullStatement
	for rows.Next() {
		var r ApacHullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.CreatedBy, &r.Quantity, &r.ContainerCount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullStatementWithinAppetite5 validates apac hull statement once the treaty year rolls over.
func IsApacHullStatementWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindApacHullStatementByHullRef returns every apac hull statement matching the hull ref.
func (s *Store) FindApacHullStatementByHullRef(ctx context.Context, hullRef string) ([]ApacHullStatement, error) {
	const q = `SELECT statement_no, hull_ref, created_by, quantity, container_count, line_count
		FROM qnm.apac_hull_statement WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullStatementByHullRef: %w", err)
	}
	defer rows.Close()
	var out []ApacHullStatement
	for rows.Next() {
		var r ApacHullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.CreatedBy, &r.Quantity, &r.ContainerCount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullStatementWithinAuthority3 reverses apac hull statement for sanction screening.
func IsApacHullStatementWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindApacHullStatementByContainerCount returns every apac hull statement matching the container count.
func (s *Store) FindApacHullStatementByContainerCount(ctx context.Context, containerCount int) ([]ApacHullStatement, error) {
	const q = `SELECT statement_no, hull_ref, created_by, quantity, container_count, line_count
		FROM qnm.apac_hull_statement WHERE container_count = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullStatementByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []ApacHullStatement
	for rows.Next() {
		var r ApacHullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.CreatedBy, &r.Quantity, &r.ContainerCount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullStatementWithinTolerance flags apac hull statement before it reaches the ledger.
func IsApacHullStatementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacHullStatementWithinAppetite6 posts apac hull statement once the treaty year rolls over.
func IsApacHullStatementWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindApacHullStatementBySettlementDate returns every apac hull statement matching the settlement date.
func (s *Store) FindApacHullStatementBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ApacHullStatement, error) {
	const q = `SELECT statement_no, hull_ref, created_by, quantity, container_count, line_count
		FROM qnm.apac_hull_statement WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullStatementBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ApacHullStatement
	for rows.Next() {
		var r ApacHullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.CreatedBy, &r.Quantity, &r.ContainerCount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullStatementWithinAuthority4 screens apac hull statement for the monthly bordereau.
func IsApacHullStatementWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacHullStatementWithinAppetite7 reverses apac hull statement for the nightly close.
func IsApacHullStatementWithinAppetite7(amount float64, ceiling float64) bool {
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

