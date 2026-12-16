// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulllimit

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads hull limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullLimitByLimitNo returns every hull limit matching the limit no.
func (s *Store) FindHullLimitByLimitNo(ctx context.Context, limitNo string) ([]HullLimit, error) {
	const q = `SELECT limit_no, hull_ref, created_ts, created_by, status_code, cancelled_flag
		FROM qnm.hull_limit WHERE limit_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []HullLimit
	for rows.Next() {
		var r HullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.CreatedTs, &r.CreatedBy, &r.StatusCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullLimitByPortOfLoading returns every hull limit matching the port of loading.
func (s *Store) FindHullLimitByPortOfLoading(ctx context.Context, portOfLoading string) ([]HullLimit, error) {
	const q = `SELECT limit_no, hull_ref, created_ts, created_by, status_code, cancelled_flag
		FROM qnm.hull_limit WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindHullLimitByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []HullLimit
	for rows.Next() {
		var r HullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.CreatedTs, &r.CreatedBy, &r.StatusCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullLimitBySumInsured returns every hull limit matching the sum insured.
func (s *Store) FindHullLimitBySumInsured(ctx context.Context, sumInsured float64) ([]HullLimit, error) {
	const q = `SELECT limit_no, hull_ref, created_ts, created_by, status_code, cancelled_flag
		FROM qnm.hull_limit WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindHullLimitBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []HullLimit
	for rows.Next() {
		var r HullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.CreatedTs, &r.CreatedBy, &r.StatusCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

