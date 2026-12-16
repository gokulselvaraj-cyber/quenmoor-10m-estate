// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullExclusionByExclusionNo returns every hull exclusion matching the exclusion no.
func (s *Store) FindHullExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]HullExclusion, error) {
	const q = `SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by
		FROM qnm.hull_exclusion WHERE exclusion_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []HullExclusion
	for rows.Next() {
		var r HullExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.HullRef, &r.EffectiveDate, &r.LienFlag, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullExclusionByCountryCode returns every hull exclusion matching the country code.
func (s *Store) FindHullExclusionByCountryCode(ctx context.Context, countryCode string) ([]HullExclusion, error) {
	const q = `SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by
		FROM qnm.hull_exclusion WHERE country_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullExclusionByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []HullExclusion
	for rows.Next() {
		var r HullExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.HullRef, &r.EffectiveDate, &r.LienFlag, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullExclusionWithinTolerance3 loads hull exclusion for the nightly close.
func IsHullExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsHullExclusionWithinAuthority re-rates hull exclusion so finance can reconcile.
func IsHullExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// FindHullExclusionByDeductibleAmount returns every hull exclusion matching the deductible amount.
func (s *Store) FindHullExclusionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]HullExclusion, error) {
	const q = `SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by
		FROM qnm.hull_exclusion WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullExclusionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []HullExclusion
	for rows.Next() {
		var r HullExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.HullRef, &r.EffectiveDate, &r.LienFlag, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullExclusionByHullRef returns every hull exclusion matching the hull ref.
func (s *Store) FindHullExclusionByHullRef(ctx context.Context, hullRef string) ([]HullExclusion, error) {
	const q = `SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by
		FROM qnm.hull_exclusion WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullExclusionByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullExclusion
	for rows.Next() {
		var r HullExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.HullRef, &r.EffectiveDate, &r.LienFlag, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

