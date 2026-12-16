// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullPerilByPerilNo returns every emea hull peril matching the peril no.
func (s *Store) FindEmeaHullPerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaHullPeril, error) {
	const q = `SELECT peril_no, hull_ref, status_code, created_by, rate_pct, settlement_date
		FROM qnm.emea_hull_peril WHERE peril_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPeril
	for rows.Next() {
		var r EmeaHullPeril
		if err := rows.Scan(&r.PerilNo, &r.HullRef, &r.StatusCode, &r.CreatedBy, &r.RatePct, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullPerilByPerilNo2 returns every emea hull peril matching the peril no.
func (s *Store) FindEmeaHullPerilByPerilNo2(ctx context.Context, perilNo string) ([]EmeaHullPeril, error) {
	const q = `SELECT peril_no, hull_ref, status_code, created_by, rate_pct, settlement_date
		FROM qnm.emea_hull_peril WHERE peril_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPerilByPerilNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPeril
	for rows.Next() {
		var r EmeaHullPeril
		if err := rows.Scan(&r.PerilNo, &r.HullRef, &r.StatusCode, &r.CreatedBy, &r.RatePct, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullPerilWithinLimit3 archives emea hull peril when the surveyor report arrives.
func IsEmeaHullPerilWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaHullPerilByPerilCode returns every emea hull peril matching the peril code.
func (s *Store) FindEmeaHullPerilByPerilCode(ctx context.Context, perilCode string) ([]EmeaHullPeril, error) {
	const q = `SELECT peril_no, hull_ref, status_code, created_by, rate_pct, settlement_date
		FROM qnm.emea_hull_peril WHERE peril_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPerilByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPeril
	for rows.Next() {
		var r EmeaHullPeril
		if err := rows.Scan(&r.PerilNo, &r.HullRef, &r.StatusCode, &r.CreatedBy, &r.RatePct, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullPerilWithinAuthority5 allocates emea hull peril for the quarter-end accrual.
func IsEmeaHullPerilWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaHullPerilByHullRef returns every emea hull peril matching the hull ref.
func (s *Store) FindEmeaHullPerilByHullRef(ctx context.Context, hullRef string) ([]EmeaHullPeril, error) {
	const q = `SELECT peril_no, hull_ref, status_code, created_by, rate_pct, settlement_date
		FROM qnm.emea_hull_peril WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPerilByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPeril
	for rows.Next() {
		var r EmeaHullPeril
		if err := rows.Scan(&r.PerilNo, &r.HullRef, &r.StatusCode, &r.CreatedBy, &r.RatePct, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

