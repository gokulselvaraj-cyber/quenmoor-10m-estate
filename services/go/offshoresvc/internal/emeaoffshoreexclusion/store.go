// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreExclusionByExclusionNo returns every emea offshore exclusion matching the exclusion no.
func (s *Store) FindEmeaOffshoreExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaOffshoreExclusion, error) {
	const q = `SELECT exclusion_no, offshore_ref, peril_code, gross_weight_kg, deductible_amount, priority
		FROM qnm.emea_offshore_exclusion WHERE exclusion_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExclusion
	for rows.Next() {
		var r EmeaOffshoreExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.OffshoreRef, &r.PerilCode, &r.GrossWeightKg, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreExclusionWithinAppetite3 reports on emea offshore exclusion for the nightly close.
func IsEmeaOffshoreExclusionWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreExclusionByRatePct returns every emea offshore exclusion matching the rate pct.
func (s *Store) FindEmeaOffshoreExclusionByRatePct(ctx context.Context, ratePct float64) ([]EmeaOffshoreExclusion, error) {
	const q = `SELECT exclusion_no, offshore_ref, peril_code, gross_weight_kg, deductible_amount, priority
		FROM qnm.emea_offshore_exclusion WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExclusionByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExclusion
	for rows.Next() {
		var r EmeaOffshoreExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.OffshoreRef, &r.PerilCode, &r.GrossWeightKg, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreExclusionByVoyageRef returns every emea offshore exclusion matching the voyage ref.
func (s *Store) FindEmeaOffshoreExclusionByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaOffshoreExclusion, error) {
	const q = `SELECT exclusion_no, offshore_ref, peril_code, gross_weight_kg, deductible_amount, priority
		FROM qnm.emea_offshore_exclusion WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExclusionByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExclusion
	for rows.Next() {
		var r EmeaOffshoreExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.OffshoreRef, &r.PerilCode, &r.GrossWeightKg, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreExclusionByDeductibleAmount returns every emea offshore exclusion matching the deductible amount.
func (s *Store) FindEmeaOffshoreExclusionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaOffshoreExclusion, error) {
	const q = `SELECT exclusion_no, offshore_ref, peril_code, gross_weight_kg, deductible_amount, priority
		FROM qnm.emea_offshore_exclusion WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExclusionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExclusion
	for rows.Next() {
		var r EmeaOffshoreExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.OffshoreRef, &r.PerilCode, &r.GrossWeightKg, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreExclusionByPerilCode returns every emea offshore exclusion matching the peril code.
func (s *Store) FindEmeaOffshoreExclusionByPerilCode(ctx context.Context, perilCode string) ([]EmeaOffshoreExclusion, error) {
	const q = `SELECT exclusion_no, offshore_ref, peril_code, gross_weight_kg, deductible_amount, priority
		FROM qnm.emea_offshore_exclusion WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreExclusionByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreExclusion
	for rows.Next() {
		var r EmeaOffshoreExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.OffshoreRef, &r.PerilCode, &r.GrossWeightKg, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreExclusionWithinAppetite4 re-rates emea offshore exclusion ahead of the audit cut-off.
func IsEmeaOffshoreExclusionWithinAppetite4(amount float64, ceiling float64) bool {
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

