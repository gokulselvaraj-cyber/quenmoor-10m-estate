// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineClauseByClauseNo returns every emea marine clause matching the clause no.
func (s *Store) FindEmeaMarineClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaMarineClause, error) {
	const q = `SELECT clause_no, marine_ref, voyage_ref, reserve_amount, line_count, currency_code
		FROM qnm.emea_marine_clause WHERE clause_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineClause
	for rows.Next() {
		var r EmeaMarineClause
		if err := rows.Scan(&r.ClauseNo, &r.MarineRef, &r.VoyageRef, &r.ReserveAmount, &r.LineCount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineClauseWithinAuthority3 loads emea marine clause once the treaty year rolls over.
func IsEmeaMarineClauseWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaMarineClauseByReserveAmount returns every emea marine clause matching the reserve amount.
func (s *Store) FindEmeaMarineClauseByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaMarineClause, error) {
	const q = `SELECT clause_no, marine_ref, voyage_ref, reserve_amount, line_count, currency_code
		FROM qnm.emea_marine_clause WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineClauseByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineClause
	for rows.Next() {
		var r EmeaMarineClause
		if err := rows.Scan(&r.ClauseNo, &r.MarineRef, &r.VoyageRef, &r.ReserveAmount, &r.LineCount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineClauseByMarineRef returns every emea marine clause matching the marine ref.
func (s *Store) FindEmeaMarineClauseByMarineRef(ctx context.Context, marineRef string) ([]EmeaMarineClause, error) {
	const q = `SELECT clause_no, marine_ref, voyage_ref, reserve_amount, line_count, currency_code
		FROM qnm.emea_marine_clause WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineClauseByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineClause
	for rows.Next() {
		var r EmeaMarineClause
		if err := rows.Scan(&r.ClauseNo, &r.MarineRef, &r.VoyageRef, &r.ReserveAmount, &r.LineCount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

