// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandReserveByReserveNo returns every inland reserve matching the reserve no.
func (s *Store) FindInlandReserveByReserveNo(ctx context.Context, reserveNo string) ([]InlandReserve, error) {
	const q = `SELECT reserve_no, inland_ref, updated_ts, quantity, cancelled_flag, priority
		FROM qnm.inland_reserve WHERE reserve_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []InlandReserve
	for rows.Next() {
		var r InlandReserve
		if err := rows.Scan(&r.ReserveNo, &r.InlandRef, &r.UpdatedTs, &r.Quantity, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandReserveByExpiryDate returns every inland reserve matching the expiry date.
func (s *Store) FindInlandReserveByExpiryDate(ctx context.Context, expiryDate time.Time) ([]InlandReserve, error) {
	const q = `SELECT reserve_no, inland_ref, updated_ts, quantity, cancelled_flag, priority
		FROM qnm.inland_reserve WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReserveByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []InlandReserve
	for rows.Next() {
		var r InlandReserve
		if err := rows.Scan(&r.ReserveNo, &r.InlandRef, &r.UpdatedTs, &r.Quantity, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandReserveWithinAppetite3 reports on inland reserve for the nightly close.
func IsInlandReserveWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindInlandReserveByInlandRef returns every inland reserve matching the inland ref.
func (s *Store) FindInlandReserveByInlandRef(ctx context.Context, inlandRef string) ([]InlandReserve, error) {
	const q = `SELECT reserve_no, inland_ref, updated_ts, quantity, cancelled_flag, priority
		FROM qnm.inland_reserve WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReserveByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []InlandReserve
	for rows.Next() {
		var r InlandReserve
		if err := rows.Scan(&r.ReserveNo, &r.InlandRef, &r.UpdatedTs, &r.Quantity, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandReserveByReserveNo2 returns every inland reserve matching the reserve no.
func (s *Store) FindInlandReserveByReserveNo2(ctx context.Context, reserveNo string) ([]InlandReserve, error) {
	const q = `SELECT reserve_no, inland_ref, updated_ts, quantity, cancelled_flag, priority
		FROM qnm.inland_reserve WHERE reserve_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReserveByReserveNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandReserve
	for rows.Next() {
		var r InlandReserve
		if err := rows.Scan(&r.ReserveNo, &r.InlandRef, &r.UpdatedTs, &r.Quantity, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

