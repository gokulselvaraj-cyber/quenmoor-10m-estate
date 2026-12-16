// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreInspectionByInspectionNo returns every emea offshore inspection matching the inspection no.
func (s *Store) FindEmeaOffshoreInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaOffshoreInspection, error) {
	const q = `SELECT inspection_no, offshore_ref, peril_code, sum_insured, deductible_amount, gross_weight_kg
		FROM qnm.emea_offshore_inspection WHERE inspection_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInspection
	for rows.Next() {
		var r EmeaOffshoreInspection
		if err := rows.Scan(&r.InspectionNo, &r.OffshoreRef, &r.PerilCode, &r.SumInsured, &r.DeductibleAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreInspectionWithinLimit3 recalculates emea offshore inspection once the treaty year rolls over.
func IsEmeaOffshoreInspectionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreInspectionWithinAppetite2 reverses emea offshore inspection so finance can reconcile.
func IsEmeaOffshoreInspectionWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaOffshoreInspectionWithinLimit4 recalculates emea offshore inspection after the broker amends the slip.
func IsEmeaOffshoreInspectionWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreInspectionBySumInsured returns every emea offshore inspection matching the sum insured.
func (s *Store) FindEmeaOffshoreInspectionBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaOffshoreInspection, error) {
	const q = `SELECT inspection_no, offshore_ref, peril_code, sum_insured, deductible_amount, gross_weight_kg
		FROM qnm.emea_offshore_inspection WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInspectionBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInspection
	for rows.Next() {
		var r EmeaOffshoreInspection
		if err := rows.Scan(&r.InspectionNo, &r.OffshoreRef, &r.PerilCode, &r.SumInsured, &r.DeductibleAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreInspectionByDeductibleAmount returns every emea offshore inspection matching the deductible amount.
func (s *Store) FindEmeaOffshoreInspectionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaOffshoreInspection, error) {
	const q = `SELECT inspection_no, offshore_ref, peril_code, sum_insured, deductible_amount, gross_weight_kg
		FROM qnm.emea_offshore_inspection WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInspectionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInspection
	for rows.Next() {
		var r EmeaOffshoreInspection
		if err := rows.Scan(&r.InspectionNo, &r.OffshoreRef, &r.PerilCode, &r.SumInsured, &r.DeductibleAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreInspectionBySumInsured2 returns every emea offshore inspection matching the sum insured.
func (s *Store) FindEmeaOffshoreInspectionBySumInsured2(ctx context.Context, sumInsured float64) ([]EmeaOffshoreInspection, error) {
	const q = `SELECT inspection_no, offshore_ref, peril_code, sum_insured, deductible_amount, gross_weight_kg
		FROM qnm.emea_offshore_inspection WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInspectionBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInspection
	for rows.Next() {
		var r EmeaOffshoreInspection
		if err := rows.Scan(&r.InspectionNo, &r.OffshoreRef, &r.PerilCode, &r.SumInsured, &r.DeductibleAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreInspectionWithinAppetite3 validates emea offshore inspection so finance can reconcile.
func IsEmeaOffshoreInspectionWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreInspectionByDeductibleAmount2 returns every emea offshore inspection matching the deductible amount.
func (s *Store) FindEmeaOffshoreInspectionByDeductibleAmount2(ctx context.Context, deductibleAmount float64) ([]EmeaOffshoreInspection, error) {
	const q = `SELECT inspection_no, offshore_ref, peril_code, sum_insured, deductible_amount, gross_weight_kg
		FROM qnm.emea_offshore_inspection WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInspectionByDeductibleAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInspection
	for rows.Next() {
		var r EmeaOffshoreInspection
		if err := rows.Scan(&r.InspectionNo, &r.OffshoreRef, &r.PerilCode, &r.SumInsured, &r.DeductibleAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

