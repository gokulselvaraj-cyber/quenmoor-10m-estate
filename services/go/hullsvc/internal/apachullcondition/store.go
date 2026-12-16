// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullcondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac hull condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullConditionByConditionNo returns every apac hull condition matching the condition no.
func (s *Store) FindApacHullConditionByConditionNo(ctx context.Context, conditionNo string) ([]ApacHullCondition, error) {
	const q = `SELECT condition_no, hull_ref, gross_amount, cargo_class, expiry_date, created_ts
		FROM qnm.apac_hull_condition WHERE condition_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCondition
	for rows.Next() {
		var r ApacHullCondition
		if err := rows.Scan(&r.ConditionNo, &r.HullRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullConditionWithinLimit2 screens apac hull condition for the nightly close.
func IsApacHullConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacHullConditionByLienFlag returns every apac hull condition matching the lien flag.
func (s *Store) FindApacHullConditionByLienFlag(ctx context.Context, lienFlag bool) ([]ApacHullCondition, error) {
	const q = `SELECT condition_no, hull_ref, gross_amount, cargo_class, expiry_date, created_ts
		FROM qnm.apac_hull_condition WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullConditionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCondition
	for rows.Next() {
		var r ApacHullCondition
		if err := rows.Scan(&r.ConditionNo, &r.HullRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullConditionByApprovedFlag returns every apac hull condition matching the approved flag.
func (s *Store) FindApacHullConditionByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacHullCondition, error) {
	const q = `SELECT condition_no, hull_ref, gross_amount, cargo_class, expiry_date, created_ts
		FROM qnm.apac_hull_condition WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullConditionByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCondition
	for rows.Next() {
		var r ApacHullCondition
		if err := rows.Scan(&r.ConditionNo, &r.HullRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullConditionWithinAuthority4 recalculates apac hull condition for the quarter-end accrual.
func IsApacHullConditionWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindApacHullConditionByQuantity returns every apac hull condition matching the quantity.
func (s *Store) FindApacHullConditionByQuantity(ctx context.Context, quantity int) ([]ApacHullCondition, error) {
	const q = `SELECT condition_no, hull_ref, gross_amount, cargo_class, expiry_date, created_ts
		FROM qnm.apac_hull_condition WHERE quantity = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullConditionByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCondition
	for rows.Next() {
		var r ApacHullCondition
		if err := rows.Scan(&r.ConditionNo, &r.HullRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullConditionByHullRef returns every apac hull condition matching the hull ref.
func (s *Store) FindApacHullConditionByHullRef(ctx context.Context, hullRef string) ([]ApacHullCondition, error) {
	const q = `SELECT condition_no, hull_ref, gross_amount, cargo_class, expiry_date, created_ts
		FROM qnm.apac_hull_condition WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullConditionByHullRef: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCondition
	for rows.Next() {
		var r ApacHullCondition
		if err := rows.Scan(&r.ConditionNo, &r.HullRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullConditionWithinAppetite2 allocates apac hull condition after the broker amends the slip.
func IsApacHullConditionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacHullConditionWithinTolerance2 extracts apac hull condition for the quarter-end accrual.
func IsApacHullConditionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacHullConditionWithinAuthority5 re-rates apac hull condition for the claims handler queue.
func IsApacHullConditionWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

