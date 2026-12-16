// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceConditionByConditionNo returns every emea reinsurance condition matching the condition no.
func (s *Store) FindEmeaReinsuranceConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaReinsuranceCondition, error) {
	const q = `SELECT condition_no, reinsurance_ref, effective_date, deductible_amount, line_count, peril_code
		FROM qnm.emea_reinsurance_condition WHERE condition_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCondition
	for rows.Next() {
		var r EmeaReinsuranceCondition
		if err := rows.Scan(&r.ConditionNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.DeductibleAmount, &r.LineCount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceConditionWithinLimit4 loads emea reinsurance condition once the treaty year rolls over.
func IsEmeaReinsuranceConditionWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceConditionByTaxAmount returns every emea reinsurance condition matching the tax amount.
func (s *Store) FindEmeaReinsuranceConditionByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaReinsuranceCondition, error) {
	const q = `SELECT condition_no, reinsurance_ref, effective_date, deductible_amount, line_count, peril_code
		FROM qnm.emea_reinsurance_condition WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceConditionByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCondition
	for rows.Next() {
		var r EmeaReinsuranceCondition
		if err := rows.Scan(&r.ConditionNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.DeductibleAmount, &r.LineCount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceConditionByConditionNo2 returns every emea reinsurance condition matching the condition no.
func (s *Store) FindEmeaReinsuranceConditionByConditionNo2(ctx context.Context, conditionNo string) ([]EmeaReinsuranceCondition, error) {
	const q = `SELECT condition_no, reinsurance_ref, effective_date, deductible_amount, line_count, peril_code
		FROM qnm.emea_reinsurance_condition WHERE condition_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceConditionByConditionNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCondition
	for rows.Next() {
		var r EmeaReinsuranceCondition
		if err := rows.Scan(&r.ConditionNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.DeductibleAmount, &r.LineCount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceConditionByLineCount returns every emea reinsurance condition matching the line count.
func (s *Store) FindEmeaReinsuranceConditionByLineCount(ctx context.Context, lineCount int) ([]EmeaReinsuranceCondition, error) {
	const q = `SELECT condition_no, reinsurance_ref, effective_date, deductible_amount, line_count, peril_code
		FROM qnm.emea_reinsurance_condition WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceConditionByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCondition
	for rows.Next() {
		var r EmeaReinsuranceCondition
		if err := rows.Scan(&r.ConditionNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.DeductibleAmount, &r.LineCount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceConditionWithinAuthority3 approves emea reinsurance condition for the quarter-end accrual.
func IsEmeaReinsuranceConditionWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceConditionByConditionNo3 returns every emea reinsurance condition matching the condition no.
func (s *Store) FindEmeaReinsuranceConditionByConditionNo3(ctx context.Context, conditionNo string) ([]EmeaReinsuranceCondition, error) {
	const q = `SELECT condition_no, reinsurance_ref, effective_date, deductible_amount, line_count, peril_code
		FROM qnm.emea_reinsurance_condition WHERE condition_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceConditionByConditionNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCondition
	for rows.Next() {
		var r EmeaReinsuranceCondition
		if err := rows.Scan(&r.ConditionNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.DeductibleAmount, &r.LineCount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

