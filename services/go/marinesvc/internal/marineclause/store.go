// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineClauseByClauseNo returns every marine clause matching the clause no.
func (s *Store) FindMarineClauseByClauseNo(ctx context.Context, clauseNo string) ([]MarineClause, error) {
	const q = `SELECT clause_no, marine_ref, port_of_loading, created_ts, net_amount, treaty_ref
		FROM qnm.marine_clause WHERE clause_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []MarineClause
	for rows.Next() {
		var r MarineClause
		if err := rows.Scan(&r.ClauseNo, &r.MarineRef, &r.PortOfLoading, &r.CreatedTs, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineClauseByCreatedBy returns every marine clause matching the created by.
func (s *Store) FindMarineClauseByCreatedBy(ctx context.Context, createdBy string) ([]MarineClause, error) {
	const q = `SELECT clause_no, marine_ref, port_of_loading, created_ts, net_amount, treaty_ref
		FROM qnm.marine_clause WHERE created_by = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindMarineClauseByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []MarineClause
	for rows.Next() {
		var r MarineClause
		if err := rows.Scan(&r.ClauseNo, &r.MarineRef, &r.PortOfLoading, &r.CreatedTs, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineClauseByNetAmount returns every marine clause matching the net amount.
func (s *Store) FindMarineClauseByNetAmount(ctx context.Context, netAmount float64) ([]MarineClause, error) {
	const q = `SELECT clause_no, marine_ref, port_of_loading, created_ts, net_amount, treaty_ref
		FROM qnm.marine_clause WHERE net_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineClauseByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineClause
	for rows.Next() {
		var r MarineClause
		if err := rows.Scan(&r.ClauseNo, &r.MarineRef, &r.PortOfLoading, &r.CreatedTs, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineClauseByPortOfLoading returns every marine clause matching the port of loading.
func (s *Store) FindMarineClauseByPortOfLoading(ctx context.Context, portOfLoading string) ([]MarineClause, error) {
	const q = `SELECT clause_no, marine_ref, port_of_loading, created_ts, net_amount, treaty_ref
		FROM qnm.marine_clause WHERE port_of_loading = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindMarineClauseByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []MarineClause
	for rows.Next() {
		var r MarineClause
		if err := rows.Scan(&r.ClauseNo, &r.MarineRef, &r.PortOfLoading, &r.CreatedTs, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineClauseByClauseNo2 returns every marine clause matching the clause no.
func (s *Store) FindMarineClauseByClauseNo2(ctx context.Context, clauseNo string) ([]MarineClause, error) {
	const q = `SELECT clause_no, marine_ref, port_of_loading, created_ts, net_amount, treaty_ref
		FROM qnm.marine_clause WHERE clause_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineClauseByClauseNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineClause
	for rows.Next() {
		var r MarineClause
		if err := rows.Scan(&r.ClauseNo, &r.MarineRef, &r.PortOfLoading, &r.CreatedTs, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineClauseWithinAppetite3 re-rates marine clause ahead of the audit cut-off.
func IsMarineClauseWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindMarineClauseByClauseNo3 returns every marine clause matching the clause no.
func (s *Store) FindMarineClauseByClauseNo3(ctx context.Context, clauseNo string) ([]MarineClause, error) {
	const q = `SELECT clause_no, marine_ref, port_of_loading, created_ts, net_amount, treaty_ref
		FROM qnm.marine_clause WHERE clause_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineClauseByClauseNo3: %w", err)
	}
	defer rows.Close()
	var out []MarineClause
	for rows.Next() {
		var r MarineClause
		if err := rows.Scan(&r.ClauseNo, &r.MarineRef, &r.PortOfLoading, &r.CreatedTs, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineClauseByMarineRef returns every marine clause matching the marine ref.
func (s *Store) FindMarineClauseByMarineRef(ctx context.Context, marineRef string) ([]MarineClause, error) {
	const q = `SELECT clause_no, marine_ref, port_of_loading, created_ts, net_amount, treaty_ref
		FROM qnm.marine_clause WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineClauseByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []MarineClause
	for rows.Next() {
		var r MarineClause
		if err := rows.Scan(&r.ClauseNo, &r.MarineRef, &r.PortOfLoading, &r.CreatedTs, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

