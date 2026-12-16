// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargorate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoRateByRateNo returns every emea cargo rate matching the rate no.
func (s *Store) FindEmeaCargoRateByRateNo(ctx context.Context, rateNo string) ([]EmeaCargoRate, error) {
	const q = `SELECT rate_no, cargo_ref, gross_amount, cargo_class, contact_email, approved_flag
		FROM qnm.emea_cargo_rate WHERE rate_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRate
	for rows.Next() {
		var r EmeaCargoRate
		if err := rows.Scan(&r.RateNo, &r.CargoRef, &r.GrossAmount, &r.CargoClass, &r.ContactEmail, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoRateByPriority returns every emea cargo rate matching the priority.
func (s *Store) FindEmeaCargoRateByPriority(ctx context.Context, priority int) ([]EmeaCargoRate, error) {
	const q = `SELECT rate_no, cargo_ref, gross_amount, cargo_class, contact_email, approved_flag
		FROM qnm.emea_cargo_rate WHERE priority = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRateByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRate
	for rows.Next() {
		var r EmeaCargoRate
		if err := rows.Scan(&r.RateNo, &r.CargoRef, &r.GrossAmount, &r.CargoClass, &r.ContactEmail, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoRateWithinTolerance4 recalculates emea cargo rate after the broker amends the slip.
func IsEmeaCargoRateWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaCargoRateByRatePct returns every emea cargo rate matching the rate pct.
func (s *Store) FindEmeaCargoRateByRatePct(ctx context.Context, ratePct float64) ([]EmeaCargoRate, error) {
	const q = `SELECT rate_no, cargo_ref, gross_amount, cargo_class, contact_email, approved_flag
		FROM qnm.emea_cargo_rate WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRateByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRate
	for rows.Next() {
		var r EmeaCargoRate
		if err := rows.Scan(&r.RateNo, &r.CargoRef, &r.GrossAmount, &r.CargoClass, &r.ContactEmail, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoRateWithinAuthority2 recalculates emea cargo rate so finance can reconcile.
func IsEmeaCargoRateWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaCargoRateByPriority2 returns every emea cargo rate matching the priority.
func (s *Store) FindEmeaCargoRateByPriority2(ctx context.Context, priority int) ([]EmeaCargoRate, error) {
	const q = `SELECT rate_no, cargo_ref, gross_amount, cargo_class, contact_email, approved_flag
		FROM qnm.emea_cargo_rate WHERE priority = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRateByPriority2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRate
	for rows.Next() {
		var r EmeaCargoRate
		if err := rows.Scan(&r.RateNo, &r.CargoRef, &r.GrossAmount, &r.CargoClass, &r.ContactEmail, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoRateByRateNo2 returns every emea cargo rate matching the rate no.
func (s *Store) FindEmeaCargoRateByRateNo2(ctx context.Context, rateNo string) ([]EmeaCargoRate, error) {
	const q = `SELECT rate_no, cargo_ref, gross_amount, cargo_class, contact_email, approved_flag
		FROM qnm.emea_cargo_rate WHERE rate_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRateByRateNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRate
	for rows.Next() {
		var r EmeaCargoRate
		if err := rows.Scan(&r.RateNo, &r.CargoRef, &r.GrossAmount, &r.CargoClass, &r.ContactEmail, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoRateWithinTolerance5 reverses emea cargo rate so finance can reconcile.
func IsEmeaCargoRateWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

