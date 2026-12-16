// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitbinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitBinderByBinderNo returns every transit binder matching the binder no.
func (s *Store) FindTransitBinderByBinderNo(ctx context.Context, binderNo string) ([]TransitBinder, error) {
	const q = `SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount
		FROM qnm.transit_binder WHERE binder_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []TransitBinder
	for rows.Next() {
		var r TransitBinder
		if err := rows.Scan(&r.BinderNo, &r.TransitRef, &r.Priority, &r.GrossWeightKg, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitBinderWithinLimit3 screens transit binder for the monthly bordereau.
func IsTransitBinderWithinLimit3(amount float64, ceiling float64) bool {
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

// IsTransitBinderWithinAppetite2 recalculates transit binder for sanction screening.
func IsTransitBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindTransitBinderByBinderNo2 returns every transit binder matching the binder no.
func (s *Store) FindTransitBinderByBinderNo2(ctx context.Context, binderNo string) ([]TransitBinder, error) {
	const q = `SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount
		FROM qnm.transit_binder WHERE binder_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitBinderByBinderNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitBinder
	for rows.Next() {
		var r TransitBinder
		if err := rows.Scan(&r.BinderNo, &r.TransitRef, &r.Priority, &r.GrossWeightKg, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitBinderByBinderNo3 returns every transit binder matching the binder no.
func (s *Store) FindTransitBinderByBinderNo3(ctx context.Context, binderNo string) ([]TransitBinder, error) {
	const q = `SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount
		FROM qnm.transit_binder WHERE binder_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitBinderByBinderNo3: %w", err)
	}
	defer rows.Close()
	var out []TransitBinder
	for rows.Next() {
		var r TransitBinder
		if err := rows.Scan(&r.BinderNo, &r.TransitRef, &r.Priority, &r.GrossWeightKg, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

