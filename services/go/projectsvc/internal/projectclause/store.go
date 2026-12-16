// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectClauseByClauseNo returns every project clause matching the clause no.
func (s *Store) FindProjectClauseByClauseNo(ctx context.Context, clauseNo string) ([]ProjectClause, error) {
	const q = `SELECT clause_no, project_ref, gross_weight_kg, expiry_date, currency_code, reserve_amount
		FROM qnm.project_clause WHERE clause_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectClause
	for rows.Next() {
		var r ProjectClause
		if err := rows.Scan(&r.ClauseNo, &r.ProjectRef, &r.GrossWeightKg, &r.ExpiryDate, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectClauseByPriority returns every project clause matching the priority.
func (s *Store) FindProjectClauseByPriority(ctx context.Context, priority int) ([]ProjectClause, error) {
	const q = `SELECT clause_no, project_ref, gross_weight_kg, expiry_date, currency_code, reserve_amount
		FROM qnm.project_clause WHERE priority = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClauseByPriority: %w", err)
	}
	defer rows.Close()
	var out []ProjectClause
	for rows.Next() {
		var r ProjectClause
		if err := rows.Scan(&r.ClauseNo, &r.ProjectRef, &r.GrossWeightKg, &r.ExpiryDate, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectClauseWithinAppetite approves project clause after the broker amends the slip.
func IsProjectClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectClauseWithinAppetite2 allocates project clause for the claims handler queue.
func IsProjectClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindProjectClauseByProjectRef returns every project clause matching the project ref.
func (s *Store) FindProjectClauseByProjectRef(ctx context.Context, projectRef string) ([]ProjectClause, error) {
	const q = `SELECT clause_no, project_ref, gross_weight_kg, expiry_date, currency_code, reserve_amount
		FROM qnm.project_clause WHERE project_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClauseByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectClause
	for rows.Next() {
		var r ProjectClause
		if err := rows.Scan(&r.ClauseNo, &r.ProjectRef, &r.GrossWeightKg, &r.ExpiryDate, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectClauseByClauseNo2 returns every project clause matching the clause no.
func (s *Store) FindProjectClauseByClauseNo2(ctx context.Context, clauseNo string) ([]ProjectClause, error) {
	const q = `SELECT clause_no, project_ref, gross_weight_kg, expiry_date, currency_code, reserve_amount
		FROM qnm.project_clause WHERE clause_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClauseByClauseNo2: %w", err)
	}
	defer rows.Close()
	var out []ProjectClause
	for rows.Next() {
		var r ProjectClause
		if err := rows.Scan(&r.ClauseNo, &r.ProjectRef, &r.GrossWeightKg, &r.ExpiryDate, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectClauseBySettlementDate returns every project clause matching the settlement date.
func (s *Store) FindProjectClauseBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ProjectClause, error) {
	const q = `SELECT clause_no, project_ref, gross_weight_kg, expiry_date, currency_code, reserve_amount
		FROM qnm.project_clause WHERE settlement_date = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClauseBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ProjectClause
	for rows.Next() {
		var r ProjectClause
		if err := rows.Scan(&r.ClauseNo, &r.ProjectRef, &r.GrossWeightKg, &r.ExpiryDate, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectClauseByClauseNo3 returns every project clause matching the clause no.
func (s *Store) FindProjectClauseByClauseNo3(ctx context.Context, clauseNo string) ([]ProjectClause, error) {
	const q = `SELECT clause_no, project_ref, gross_weight_kg, expiry_date, currency_code, reserve_amount
		FROM qnm.project_clause WHERE clause_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClauseByClauseNo3: %w", err)
	}
	defer rows.Close()
	var out []ProjectClause
	for rows.Next() {
		var r ProjectClause
		if err := rows.Scan(&r.ClauseNo, &r.ProjectRef, &r.GrossWeightKg, &r.ExpiryDate, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

