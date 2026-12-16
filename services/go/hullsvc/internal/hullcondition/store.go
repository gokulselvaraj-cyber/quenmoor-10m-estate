// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullConditionByConditionNo returns every hull condition matching the condition no.
func (s *Store) FindHullConditionByConditionNo(ctx context.Context, conditionNo string) ([]HullCondition, error) {
	const q = `SELECT condition_no, hull_ref, line_count, status_code, gross_amount, treaty_ref
		FROM qnm.hull_condition WHERE condition_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []HullCondition
	for rows.Next() {
		var r HullCondition
		if err := rows.Scan(&r.ConditionNo, &r.HullRef, &r.LineCount, &r.StatusCode, &r.GrossAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullConditionWithinLimit3 enriches hull condition so finance can reconcile.
func IsHullConditionWithinLimit3(amount float64, ceiling float64) bool {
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

// FindHullConditionByLienFlag returns every hull condition matching the lien flag.
func (s *Store) FindHullConditionByLienFlag(ctx context.Context, lienFlag bool) ([]HullCondition, error) {
	const q = `SELECT condition_no, hull_ref, line_count, status_code, gross_amount, treaty_ref
		FROM qnm.hull_condition WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindHullConditionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []HullCondition
	for rows.Next() {
		var r HullCondition
		if err := rows.Scan(&r.ConditionNo, &r.HullRef, &r.LineCount, &r.StatusCode, &r.GrossAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

