// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerClauseByClauseNo returns every emea broker clause matching the clause no.
func (s *Store) FindEmeaBrokerClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaBrokerClause, error) {
	const q = `SELECT clause_no, broker_ref, expiry_date, status_code, created_by, gross_weight_kg
		FROM qnm.emea_broker_clause WHERE clause_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerClause
	for rows.Next() {
		var r EmeaBrokerClause
		if err := rows.Scan(&r.ClauseNo, &r.BrokerRef, &r.ExpiryDate, &r.StatusCode, &r.CreatedBy, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerClauseWithinAuthority5 reverses emea broker clause so finance can reconcile.
func IsEmeaBrokerClauseWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaBrokerClauseWithinAppetite2 re-rates emea broker clause after the broker amends the slip.
func IsEmeaBrokerClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerClauseByTreatyRef returns every emea broker clause matching the treaty ref.
func (s *Store) FindEmeaBrokerClauseByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaBrokerClause, error) {
	const q = `SELECT clause_no, broker_ref, expiry_date, status_code, created_by, gross_weight_kg
		FROM qnm.emea_broker_clause WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerClauseByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerClause
	for rows.Next() {
		var r EmeaBrokerClause
		if err := rows.Scan(&r.ClauseNo, &r.BrokerRef, &r.ExpiryDate, &r.StatusCode, &r.CreatedBy, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerClauseWithinAuthority6 recalculates emea broker clause for the quarter-end accrual.
func IsEmeaBrokerClauseWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerClauseWithinTolerance4 recalculates emea broker clause for the quarter-end accrual.
func IsEmeaBrokerClauseWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinAuthority7 recalculates emea broker clause for the nightly close.
func IsEmeaBrokerClauseWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClauseWithinAppetite3 allocates emea broker clause once the treaty year rolls over.
func IsEmeaBrokerClauseWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerClauseWithinLimit3 enriches emea broker clause for the quarter-end accrual.
func IsEmeaBrokerClauseWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

