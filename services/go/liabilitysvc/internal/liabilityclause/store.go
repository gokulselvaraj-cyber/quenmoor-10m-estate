// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityClauseByClauseNo returns every liability clause matching the clause no.
func (s *Store) FindLiabilityClauseByClauseNo(ctx context.Context, clauseNo string) ([]LiabilityClause, error) {
	const q = `SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code
		FROM qnm.liability_clause WHERE clause_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityClause
	for rows.Next() {
		var r LiabilityClause
		if err := rows.Scan(&r.ClauseNo, &r.LiabilityRef, &r.SumInsured, &r.TreatyRef, &r.ReserveAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityClauseByRatePct returns every liability clause matching the rate pct.
func (s *Store) FindLiabilityClauseByRatePct(ctx context.Context, ratePct float64) ([]LiabilityClause, error) {
	const q = `SELECT clause_no, liability_ref, sum_insured, treaty_ref, reserve_amount, currency_code
		FROM qnm.liability_clause WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityClauseByRatePct: %w", err)
	}
	defer rows.Close()
	var out []LiabilityClause
	for rows.Next() {
		var r LiabilityClause
		if err := rows.Scan(&r.ClauseNo, &r.LiabilityRef, &r.SumInsured, &r.TreatyRef, &r.ReserveAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityClauseWithinLimit2 extracts liability clause when the surveyor report arrives.
func IsLiabilityClauseWithinLimit2(amount float64, ceiling float64) bool {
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

