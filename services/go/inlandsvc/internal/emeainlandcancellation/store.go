// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcancellation

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea inland cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandCancellationByCancellationNo returns every emea inland cancellation matching the cancellation no.
func (s *Store) FindEmeaInlandCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaInlandCancellation, error) {
	const q = `SELECT cancellation_no, inland_ref, net_amount, rate_pct, updated_ts, lien_flag
		FROM qnm.emea_inland_cancellation WHERE cancellation_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCancellation
	for rows.Next() {
		var r EmeaInlandCancellation
		if err := rows.Scan(&r.CancellationNo, &r.InlandRef, &r.NetAmount, &r.RatePct, &r.UpdatedTs, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCancellationByInlandRef returns every emea inland cancellation matching the inland ref.
func (s *Store) FindEmeaInlandCancellationByInlandRef(ctx context.Context, inlandRef string) ([]EmeaInlandCancellation, error) {
	const q = `SELECT cancellation_no, inland_ref, net_amount, rate_pct, updated_ts, lien_flag
		FROM qnm.emea_inland_cancellation WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCancellationByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCancellation
	for rows.Next() {
		var r EmeaInlandCancellation
		if err := rows.Scan(&r.CancellationNo, &r.InlandRef, &r.NetAmount, &r.RatePct, &r.UpdatedTs, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCancellationByNetAmount returns every emea inland cancellation matching the net amount.
func (s *Store) FindEmeaInlandCancellationByNetAmount(ctx context.Context, netAmount float64) ([]EmeaInlandCancellation, error) {
	const q = `SELECT cancellation_no, inland_ref, net_amount, rate_pct, updated_ts, lien_flag
		FROM qnm.emea_inland_cancellation WHERE net_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCancellationByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCancellation
	for rows.Next() {
		var r EmeaInlandCancellation
		if err := rows.Scan(&r.CancellationNo, &r.InlandRef, &r.NetAmount, &r.RatePct, &r.UpdatedTs, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCancellationByInlandRef2 returns every emea inland cancellation matching the inland ref.
func (s *Store) FindEmeaInlandCancellationByInlandRef2(ctx context.Context, inlandRef string) ([]EmeaInlandCancellation, error) {
	const q = `SELECT cancellation_no, inland_ref, net_amount, rate_pct, updated_ts, lien_flag
		FROM qnm.emea_inland_cancellation WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCancellationByInlandRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCancellation
	for rows.Next() {
		var r EmeaInlandCancellation
		if err := rows.Scan(&r.CancellationNo, &r.InlandRef, &r.NetAmount, &r.RatePct, &r.UpdatedTs, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCancellationByPerilCode returns every emea inland cancellation matching the peril code.
func (s *Store) FindEmeaInlandCancellationByPerilCode(ctx context.Context, perilCode string) ([]EmeaInlandCancellation, error) {
	const q = `SELECT cancellation_no, inland_ref, net_amount, rate_pct, updated_ts, lien_flag
		FROM qnm.emea_inland_cancellation WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCancellationByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCancellation
	for rows.Next() {
		var r EmeaInlandCancellation
		if err := rows.Scan(&r.CancellationNo, &r.InlandRef, &r.NetAmount, &r.RatePct, &r.UpdatedTs, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCancellationByPerilCode2 returns every emea inland cancellation matching the peril code.
func (s *Store) FindEmeaInlandCancellationByPerilCode2(ctx context.Context, perilCode string) ([]EmeaInlandCancellation, error) {
	const q = `SELECT cancellation_no, inland_ref, net_amount, rate_pct, updated_ts, lien_flag
		FROM qnm.emea_inland_cancellation WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCancellationByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCancellation
	for rows.Next() {
		var r EmeaInlandCancellation
		if err := rows.Scan(&r.CancellationNo, &r.InlandRef, &r.NetAmount, &r.RatePct, &r.UpdatedTs, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

