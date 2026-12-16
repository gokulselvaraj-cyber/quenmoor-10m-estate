// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac inland clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandClauseByClauseNo returns every apac inland clause matching the clause no.
func (s *Store) FindApacInlandClauseByClauseNo(ctx context.Context, clauseNo string) ([]ApacInlandClause, error) {
	const q = `SELECT clause_no, inland_ref, updated_ts, country_code, voyage_ref, net_amount
		FROM qnm.apac_inland_clause WHERE clause_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandClause
	for rows.Next() {
		var r ApacInlandClause
		if err := rows.Scan(&r.ClauseNo, &r.InlandRef, &r.UpdatedTs, &r.CountryCode, &r.VoyageRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandClauseWithinAppetite2 archives apac inland clause for the claims handler queue.
func IsApacInlandClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

