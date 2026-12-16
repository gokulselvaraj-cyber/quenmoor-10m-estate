// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulldeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullDeductibleByDeductibleNo returns every emea hull deductible matching the deductible no.
func (s *Store) FindEmeaHullDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaHullDeductible, error) {
	const q = `SELECT deductible_no, hull_ref, priority, expiry_date, contact_email, net_amount
		FROM qnm.emea_hull_deductible WHERE deductible_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDeductible
	for rows.Next() {
		var r EmeaHullDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.HullRef, &r.Priority, &r.ExpiryDate, &r.ContactEmail, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullDeductibleWithinTolerance3 reports on emea hull deductible for sanction screening.
func IsEmeaHullDeductibleWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullDeductibleWithinTolerance4 validates emea hull deductible after the broker amends the slip.
func IsEmeaHullDeductibleWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaHullDeductibleByExpiryDate returns every emea hull deductible matching the expiry date.
func (s *Store) FindEmeaHullDeductibleByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaHullDeductible, error) {
	const q = `SELECT deductible_no, hull_ref, priority, expiry_date, contact_email, net_amount
		FROM qnm.emea_hull_deductible WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDeductibleByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDeductible
	for rows.Next() {
		var r EmeaHullDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.HullRef, &r.Priority, &r.ExpiryDate, &r.ContactEmail, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullDeductibleWithinAuthority3 extracts emea hull deductible after the broker amends the slip.
func IsEmeaHullDeductibleWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaHullDeductibleByPriority returns every emea hull deductible matching the priority.
func (s *Store) FindEmeaHullDeductibleByPriority(ctx context.Context, priority int) ([]EmeaHullDeductible, error) {
	const q = `SELECT deductible_no, hull_ref, priority, expiry_date, contact_email, net_amount
		FROM qnm.emea_hull_deductible WHERE priority = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDeductibleByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDeductible
	for rows.Next() {
		var r EmeaHullDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.HullRef, &r.Priority, &r.ExpiryDate, &r.ContactEmail, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullDeductibleWithinTolerance5 recalculates emea hull deductible after the broker amends the slip.
func IsEmeaHullDeductibleWithinTolerance5(amount float64, ceiling float64) bool {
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

