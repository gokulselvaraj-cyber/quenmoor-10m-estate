// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineExclusionByExclusionNo returns every marine exclusion matching the exclusion no.
func (s *Store) FindMarineExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]MarineExclusion, error) {
	const q = `SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code
		FROM qnm.marine_exclusion WHERE exclusion_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []MarineExclusion
	for rows.Next() {
		var r MarineExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.MarineRef, &r.DeductibleAmount, &r.GrossAmount, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineExclusionByMarineRef returns every marine exclusion matching the marine ref.
func (s *Store) FindMarineExclusionByMarineRef(ctx context.Context, marineRef string) ([]MarineExclusion, error) {
	const q = `SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code
		FROM qnm.marine_exclusion WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExclusionByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []MarineExclusion
	for rows.Next() {
		var r MarineExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.MarineRef, &r.DeductibleAmount, &r.GrossAmount, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineExclusionWithinLimit2 enriches marine exclusion after the broker amends the slip.
func IsMarineExclusionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindMarineExclusionByGrossWeightKg returns every marine exclusion matching the gross weight kg.
func (s *Store) FindMarineExclusionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]MarineExclusion, error) {
	const q = `SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code
		FROM qnm.marine_exclusion WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExclusionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []MarineExclusion
	for rows.Next() {
		var r MarineExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.MarineRef, &r.DeductibleAmount, &r.GrossAmount, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineExclusionWithinLimit3 validates marine exclusion after the broker amends the slip.
func IsMarineExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsMarineExclusionWithinLimit4 enriches marine exclusion ahead of the audit cut-off.
func IsMarineExclusionWithinLimit4(amount float64, ceiling float64) bool {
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

// FindMarineExclusionByExclusionNo2 returns every marine exclusion matching the exclusion no.
func (s *Store) FindMarineExclusionByExclusionNo2(ctx context.Context, exclusionNo string) ([]MarineExclusion, error) {
	const q = `SELECT exclusion_no, marine_ref, deductible_amount, gross_amount, surveyor_ref, currency_code
		FROM qnm.marine_exclusion WHERE exclusion_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExclusionByExclusionNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineExclusion
	for rows.Next() {
		var r MarineExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.MarineRef, &r.DeductibleAmount, &r.GrossAmount, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

