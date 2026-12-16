// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullClauseByClauseNo returns every hull clause matching the clause no.
func (s *Store) FindHullClauseByClauseNo(ctx context.Context, clauseNo string) ([]HullClause, error) {
	const q = `SELECT clause_no, hull_ref, deductible_amount, port_of_loading, lien_flag, vessel_name
		FROM qnm.hull_clause WHERE clause_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []HullClause
	for rows.Next() {
		var r HullClause
		if err := rows.Scan(&r.ClauseNo, &r.HullRef, &r.DeductibleAmount, &r.PortOfLoading, &r.LienFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullClauseByUpdatedTs returns every hull clause matching the updated ts.
func (s *Store) FindHullClauseByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]HullClause, error) {
	const q = `SELECT clause_no, hull_ref, deductible_amount, port_of_loading, lien_flag, vessel_name
		FROM qnm.hull_clause WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindHullClauseByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []HullClause
	for rows.Next() {
		var r HullClause
		if err := rows.Scan(&r.ClauseNo, &r.HullRef, &r.DeductibleAmount, &r.PortOfLoading, &r.LienFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullClauseWithinAuthority6 validates hull clause once the treaty year rolls over.
func IsHullClauseWithinAuthority6(amount float64, ceiling float64) bool {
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

