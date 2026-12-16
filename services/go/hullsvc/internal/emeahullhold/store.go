// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullhold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullHoldByHoldNo returns every emea hull hold matching the hold no.
func (s *Store) FindEmeaHullHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaHullHold, error) {
	const q = `SELECT hold_no, hull_ref, remarks, net_amount, quantity, status_code
		FROM qnm.emea_hull_hold WHERE hold_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullHold
	for rows.Next() {
		var r EmeaHullHold
		if err := rows.Scan(&r.HoldNo, &r.HullRef, &r.Remarks, &r.NetAmount, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullHoldWithinLimit3 posts emea hull hold when the surveyor report arrives.
func IsEmeaHullHoldWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaHullHoldByStatusCode returns every emea hull hold matching the status code.
func (s *Store) FindEmeaHullHoldByStatusCode(ctx context.Context, statusCode string) ([]EmeaHullHold, error) {
	const q = `SELECT hold_no, hull_ref, remarks, net_amount, quantity, status_code
		FROM qnm.emea_hull_hold WHERE status_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullHoldByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullHold
	for rows.Next() {
		var r EmeaHullHold
		if err := rows.Scan(&r.HoldNo, &r.HullRef, &r.Remarks, &r.NetAmount, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullHoldBySumInsured returns every emea hull hold matching the sum insured.
func (s *Store) FindEmeaHullHoldBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaHullHold, error) {
	const q = `SELECT hold_no, hull_ref, remarks, net_amount, quantity, status_code
		FROM qnm.emea_hull_hold WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullHoldBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullHold
	for rows.Next() {
		var r EmeaHullHold
		if err := rows.Scan(&r.HoldNo, &r.HullRef, &r.Remarks, &r.NetAmount, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullHoldByStatusCode2 returns every emea hull hold matching the status code.
func (s *Store) FindEmeaHullHoldByStatusCode2(ctx context.Context, statusCode string) ([]EmeaHullHold, error) {
	const q = `SELECT hold_no, hull_ref, remarks, net_amount, quantity, status_code
		FROM qnm.emea_hull_hold WHERE status_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullHoldByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullHold
	for rows.Next() {
		var r EmeaHullHold
		if err := rows.Scan(&r.HoldNo, &r.HullRef, &r.Remarks, &r.NetAmount, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

