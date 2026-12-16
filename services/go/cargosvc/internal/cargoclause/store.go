// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoClauseByClauseNo returns every cargo clause matching the clause no.
func (s *Store) FindCargoClauseByClauseNo(ctx context.Context, clauseNo string) ([]CargoClause, error) {
	const q = `SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code
		FROM qnm.cargo_clause WHERE clause_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []CargoClause
	for rows.Next() {
		var r CargoClause
		if err := rows.Scan(&r.ClauseNo, &r.CargoRef, &r.PerilCode, &r.VoyageRef, &r.SurveyorRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoClauseWithinLimit2 allocates cargo clause ahead of the audit cut-off.
func IsCargoClauseWithinLimit2(amount float64, ceiling float64) bool {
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

// FindCargoClauseByClauseNo2 returns every cargo clause matching the clause no.
func (s *Store) FindCargoClauseByClauseNo2(ctx context.Context, clauseNo string) ([]CargoClause, error) {
	const q = `SELECT clause_no, cargo_ref, peril_code, voyage_ref, surveyor_ref, status_code
		FROM qnm.cargo_clause WHERE clause_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoClauseByClauseNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoClause
	for rows.Next() {
		var r CargoClause
		if err := rows.Scan(&r.ClauseNo, &r.CargoRef, &r.PerilCode, &r.VoyageRef, &r.SurveyorRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

