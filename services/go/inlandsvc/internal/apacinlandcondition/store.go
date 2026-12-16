// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandcondition

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac inland condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandConditionByConditionNo returns every apac inland condition matching the condition no.
func (s *Store) FindApacInlandConditionByConditionNo(ctx context.Context, conditionNo string) ([]ApacInlandCondition, error) {
	const q = `SELECT condition_no, inland_ref, voyage_ref, rate_pct, line_count, expiry_date
		FROM qnm.apac_inland_condition WHERE condition_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandCondition
	for rows.Next() {
		var r ApacInlandCondition
		if err := rows.Scan(&r.ConditionNo, &r.InlandRef, &r.VoyageRef, &r.RatePct, &r.LineCount, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandConditionByPortOfLoading returns every apac inland condition matching the port of loading.
func (s *Store) FindApacInlandConditionByPortOfLoading(ctx context.Context, portOfLoading string) ([]ApacInlandCondition, error) {
	const q = `SELECT condition_no, inland_ref, voyage_ref, rate_pct, line_count, expiry_date
		FROM qnm.apac_inland_condition WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandConditionByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandCondition
	for rows.Next() {
		var r ApacInlandCondition
		if err := rows.Scan(&r.ConditionNo, &r.InlandRef, &r.VoyageRef, &r.RatePct, &r.LineCount, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

