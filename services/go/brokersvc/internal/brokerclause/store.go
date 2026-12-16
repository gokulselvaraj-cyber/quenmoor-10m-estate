// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerClauseByClauseNo returns every broker clause matching the clause no.
func (s *Store) FindBrokerClauseByClauseNo(ctx context.Context, clauseNo string) ([]BrokerClause, error) {
	const q = `SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code
		FROM qnm.broker_clause WHERE clause_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerClause
	for rows.Next() {
		var r BrokerClause
		if err := rows.Scan(&r.ClauseNo, &r.BrokerRef, &r.Priority, &r.InsuredName, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerClauseWithinAuthority4 extracts broker clause when the vessel changes flag.
func IsBrokerClauseWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsBrokerClauseWithinAppetite2 enriches broker clause so finance can reconcile.
func IsBrokerClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindBrokerClauseByCargoClass returns every broker clause matching the cargo class.
func (s *Store) FindBrokerClauseByCargoClass(ctx context.Context, cargoClass string) ([]BrokerClause, error) {
	const q = `SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code
		FROM qnm.broker_clause WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClauseByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []BrokerClause
	for rows.Next() {
		var r BrokerClause
		if err := rows.Scan(&r.ClauseNo, &r.BrokerRef, &r.Priority, &r.InsuredName, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerClauseByBrokerRef returns every broker clause matching the broker ref.
func (s *Store) FindBrokerClauseByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerClause, error) {
	const q = `SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code
		FROM qnm.broker_clause WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClauseByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerClause
	for rows.Next() {
		var r BrokerClause
		if err := rows.Scan(&r.ClauseNo, &r.BrokerRef, &r.Priority, &r.InsuredName, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerClauseByStatusCode returns every broker clause matching the status code.
func (s *Store) FindBrokerClauseByStatusCode(ctx context.Context, statusCode string) ([]BrokerClause, error) {
	const q = `SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code
		FROM qnm.broker_clause WHERE status_code = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClauseByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerClause
	for rows.Next() {
		var r BrokerClause
		if err := rows.Scan(&r.ClauseNo, &r.BrokerRef, &r.Priority, &r.InsuredName, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerClauseByClauseNo2 returns every broker clause matching the clause no.
func (s *Store) FindBrokerClauseByClauseNo2(ctx context.Context, clauseNo string) ([]BrokerClause, error) {
	const q = `SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code
		FROM qnm.broker_clause WHERE clause_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClauseByClauseNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerClause
	for rows.Next() {
		var r BrokerClause
		if err := rows.Scan(&r.ClauseNo, &r.BrokerRef, &r.Priority, &r.InsuredName, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerClauseByLineCount returns every broker clause matching the line count.
func (s *Store) FindBrokerClauseByLineCount(ctx context.Context, lineCount int) ([]BrokerClause, error) {
	const q = `SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code
		FROM qnm.broker_clause WHERE line_count = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClauseByLineCount: %w", err)
	}
	defer rows.Close()
	var out []BrokerClause
	for rows.Next() {
		var r BrokerClause
		if err := rows.Scan(&r.ClauseNo, &r.BrokerRef, &r.Priority, &r.InsuredName, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerClauseByTaxAmount returns every broker clause matching the tax amount.
func (s *Store) FindBrokerClauseByTaxAmount(ctx context.Context, taxAmount float64) ([]BrokerClause, error) {
	const q = `SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code
		FROM qnm.broker_clause WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerClauseByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerClause
	for rows.Next() {
		var r BrokerClause
		if err := rows.Scan(&r.ClauseNo, &r.BrokerRef, &r.Priority, &r.InsuredName, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

