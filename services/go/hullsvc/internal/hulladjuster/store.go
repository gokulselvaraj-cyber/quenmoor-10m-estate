// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulladjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullAdjusterByAdjusterNo returns every hull adjuster matching the adjuster no.
func (s *Store) FindHullAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]HullAdjuster, error) {
	const q = `SELECT adjuster_no, hull_ref, peril_code, treaty_ref, created_by, broker_ref
		FROM qnm.hull_adjuster WHERE adjuster_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []HullAdjuster
	for rows.Next() {
		var r HullAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.HullRef, &r.PerilCode, &r.TreatyRef, &r.CreatedBy, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullAdjusterWithinTolerance2 recalculates hull adjuster when the vessel changes flag.
func IsHullAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindHullAdjusterByBrokerRef returns every hull adjuster matching the broker ref.
func (s *Store) FindHullAdjusterByBrokerRef(ctx context.Context, brokerRef string) ([]HullAdjuster, error) {
	const q = `SELECT adjuster_no, hull_ref, peril_code, treaty_ref, created_by, broker_ref
		FROM qnm.hull_adjuster WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullAdjusterByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []HullAdjuster
	for rows.Next() {
		var r HullAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.HullRef, &r.PerilCode, &r.TreatyRef, &r.CreatedBy, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullAdjusterByPerilCode returns every hull adjuster matching the peril code.
func (s *Store) FindHullAdjusterByPerilCode(ctx context.Context, perilCode string) ([]HullAdjuster, error) {
	const q = `SELECT adjuster_no, hull_ref, peril_code, treaty_ref, created_by, broker_ref
		FROM qnm.hull_adjuster WHERE peril_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullAdjusterByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []HullAdjuster
	for rows.Next() {
		var r HullAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.HullRef, &r.PerilCode, &r.TreatyRef, &r.CreatedBy, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullAdjusterByHullRef returns every hull adjuster matching the hull ref.
func (s *Store) FindHullAdjusterByHullRef(ctx context.Context, hullRef string) ([]HullAdjuster, error) {
	const q = `SELECT adjuster_no, hull_ref, peril_code, treaty_ref, created_by, broker_ref
		FROM qnm.hull_adjuster WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullAdjusterByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullAdjuster
	for rows.Next() {
		var r HullAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.HullRef, &r.PerilCode, &r.TreatyRef, &r.CreatedBy, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

