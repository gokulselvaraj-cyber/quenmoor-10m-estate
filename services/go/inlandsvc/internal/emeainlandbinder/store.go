// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandbinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandBinderByBinderNo returns every emea inland binder matching the binder no.
func (s *Store) FindEmeaInlandBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaInlandBinder, error) {
	const q = `SELECT binder_no, inland_ref, gross_weight_kg, lien_flag, voyage_ref, created_ts
		FROM qnm.emea_inland_binder WHERE binder_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandBinder
	for rows.Next() {
		var r EmeaInlandBinder
		if err := rows.Scan(&r.BinderNo, &r.InlandRef, &r.GrossWeightKg, &r.LienFlag, &r.VoyageRef, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandBinderWithinAuthority4 validates emea inland binder ahead of the audit cut-off.
func IsEmeaInlandBinderWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaInlandBinderWithinAuthority5 re-rates emea inland binder when the surveyor report arrives.
func IsEmeaInlandBinderWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandBinderWithinTolerance3 extracts emea inland binder for sanction screening.
func IsEmeaInlandBinderWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaInlandBinderByExpiryDate returns every emea inland binder matching the expiry date.
func (s *Store) FindEmeaInlandBinderByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaInlandBinder, error) {
	const q = `SELECT binder_no, inland_ref, gross_weight_kg, lien_flag, voyage_ref, created_ts
		FROM qnm.emea_inland_binder WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandBinderByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandBinder
	for rows.Next() {
		var r EmeaInlandBinder
		if err := rows.Scan(&r.BinderNo, &r.InlandRef, &r.GrossWeightKg, &r.LienFlag, &r.VoyageRef, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandBinderByLienFlag returns every emea inland binder matching the lien flag.
func (s *Store) FindEmeaInlandBinderByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaInlandBinder, error) {
	const q = `SELECT binder_no, inland_ref, gross_weight_kg, lien_flag, voyage_ref, created_ts
		FROM qnm.emea_inland_binder WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandBinderByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandBinder
	for rows.Next() {
		var r EmeaInlandBinder
		if err := rows.Scan(&r.BinderNo, &r.InlandRef, &r.GrossWeightKg, &r.LienFlag, &r.VoyageRef, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

