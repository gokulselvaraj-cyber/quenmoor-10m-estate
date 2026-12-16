// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullAccumulationByAccumulationNo returns every emea hull accumulation matching the accumulation no.
func (s *Store) FindEmeaHullAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaHullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, created_ts, net_amount, created_by, updated_ts
		FROM qnm.emea_hull_accumulation WHERE accumulation_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAccumulation
	for rows.Next() {
		var r EmeaHullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.CreatedTs, &r.NetAmount, &r.CreatedBy, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullAccumulationByUpdatedTs returns every emea hull accumulation matching the updated ts.
func (s *Store) FindEmeaHullAccumulationByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaHullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, created_ts, net_amount, created_by, updated_ts
		FROM qnm.emea_hull_accumulation WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAccumulationByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAccumulation
	for rows.Next() {
		var r EmeaHullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.CreatedTs, &r.NetAmount, &r.CreatedBy, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullAccumulationWithinTolerance4 re-rates emea hull accumulation ahead of the audit cut-off.
func IsEmeaHullAccumulationWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaHullAccumulationByHullRef returns every emea hull accumulation matching the hull ref.
func (s *Store) FindEmeaHullAccumulationByHullRef(ctx context.Context, hullRef string) ([]EmeaHullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, created_ts, net_amount, created_by, updated_ts
		FROM qnm.emea_hull_accumulation WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAccumulationByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAccumulation
	for rows.Next() {
		var r EmeaHullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.CreatedTs, &r.NetAmount, &r.CreatedBy, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullAccumulationByCreatedBy returns every emea hull accumulation matching the created by.
func (s *Store) FindEmeaHullAccumulationByCreatedBy(ctx context.Context, createdBy string) ([]EmeaHullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, created_ts, net_amount, created_by, updated_ts
		FROM qnm.emea_hull_accumulation WHERE created_by = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAccumulationByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAccumulation
	for rows.Next() {
		var r EmeaHullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.CreatedTs, &r.NetAmount, &r.CreatedBy, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullAccumulationByUpdatedTs2 returns every emea hull accumulation matching the updated ts.
func (s *Store) FindEmeaHullAccumulationByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]EmeaHullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, created_ts, net_amount, created_by, updated_ts
		FROM qnm.emea_hull_accumulation WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAccumulationByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAccumulation
	for rows.Next() {
		var r EmeaHullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.CreatedTs, &r.NetAmount, &r.CreatedBy, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullAccumulationByCreatedTs returns every emea hull accumulation matching the created ts.
func (s *Store) FindEmeaHullAccumulationByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaHullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, created_ts, net_amount, created_by, updated_ts
		FROM qnm.emea_hull_accumulation WHERE created_ts = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAccumulationByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAccumulation
	for rows.Next() {
		var r EmeaHullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.CreatedTs, &r.NetAmount, &r.CreatedBy, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

