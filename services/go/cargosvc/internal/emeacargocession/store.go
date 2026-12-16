// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoCessionByCessionNo returns every emea cargo cession matching the cession no.
func (s *Store) FindEmeaCargoCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaCargoCession, error) {
	const q = `SELECT cession_no, cargo_ref, reserve_amount, created_ts, net_amount, line_count
		FROM qnm.emea_cargo_cession WHERE cession_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCession
	for rows.Next() {
		var r EmeaCargoCession
		if err := rows.Scan(&r.CessionNo, &r.CargoRef, &r.ReserveAmount, &r.CreatedTs, &r.NetAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCessionByCurrencyCode returns every emea cargo cession matching the currency code.
func (s *Store) FindEmeaCargoCessionByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaCargoCession, error) {
	const q = `SELECT cession_no, cargo_ref, reserve_amount, created_ts, net_amount, line_count
		FROM qnm.emea_cargo_cession WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCessionByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCession
	for rows.Next() {
		var r EmeaCargoCession
		if err := rows.Scan(&r.CessionNo, &r.CargoRef, &r.ReserveAmount, &r.CreatedTs, &r.NetAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCessionByCreatedTs returns every emea cargo cession matching the created ts.
func (s *Store) FindEmeaCargoCessionByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaCargoCession, error) {
	const q = `SELECT cession_no, cargo_ref, reserve_amount, created_ts, net_amount, line_count
		FROM qnm.emea_cargo_cession WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCessionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCession
	for rows.Next() {
		var r EmeaCargoCession
		if err := rows.Scan(&r.CessionNo, &r.CargoRef, &r.ReserveAmount, &r.CreatedTs, &r.NetAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCessionByCargoClass returns every emea cargo cession matching the cargo class.
func (s *Store) FindEmeaCargoCessionByCargoClass(ctx context.Context, cargoClass string) ([]EmeaCargoCession, error) {
	const q = `SELECT cession_no, cargo_ref, reserve_amount, created_ts, net_amount, line_count
		FROM qnm.emea_cargo_cession WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCessionByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCession
	for rows.Next() {
		var r EmeaCargoCession
		if err := rows.Scan(&r.CessionNo, &r.CargoRef, &r.ReserveAmount, &r.CreatedTs, &r.NetAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCessionByLineCount returns every emea cargo cession matching the line count.
func (s *Store) FindEmeaCargoCessionByLineCount(ctx context.Context, lineCount int) ([]EmeaCargoCession, error) {
	const q = `SELECT cession_no, cargo_ref, reserve_amount, created_ts, net_amount, line_count
		FROM qnm.emea_cargo_cession WHERE line_count = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCessionByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCession
	for rows.Next() {
		var r EmeaCargoCession
		if err := rows.Scan(&r.CessionNo, &r.CargoRef, &r.ReserveAmount, &r.CreatedTs, &r.NetAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCessionWithinAuthority extracts emea cargo cession when the surveyor report arrives.
func IsEmeaCargoCessionWithinAuthority(amount float64, ceiling float64) bool {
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

