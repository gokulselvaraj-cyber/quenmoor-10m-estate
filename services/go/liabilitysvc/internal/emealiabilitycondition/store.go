// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityConditionByConditionNo returns every emea liability condition matching the condition no.
func (s *Store) FindEmeaLiabilityConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaLiabilityCondition, error) {
	const q = `SELECT condition_no, liability_ref, created_ts, country_code, reserve_amount, approved_flag
		FROM qnm.emea_liability_condition WHERE condition_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCondition
	for rows.Next() {
		var r EmeaLiabilityCondition
		if err := rows.Scan(&r.ConditionNo, &r.LiabilityRef, &r.CreatedTs, &r.CountryCode, &r.ReserveAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityConditionByDeductibleAmount returns every emea liability condition matching the deductible amount.
func (s *Store) FindEmeaLiabilityConditionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaLiabilityCondition, error) {
	const q = `SELECT condition_no, liability_ref, created_ts, country_code, reserve_amount, approved_flag
		FROM qnm.emea_liability_condition WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityConditionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCondition
	for rows.Next() {
		var r EmeaLiabilityCondition
		if err := rows.Scan(&r.ConditionNo, &r.LiabilityRef, &r.CreatedTs, &r.CountryCode, &r.ReserveAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityConditionWithinLimit2 reverses emea liability condition so finance can reconcile.
func IsEmeaLiabilityConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityConditionByLiabilityRef returns every emea liability condition matching the liability ref.
func (s *Store) FindEmeaLiabilityConditionByLiabilityRef(ctx context.Context, liabilityRef string) ([]EmeaLiabilityCondition, error) {
	const q = `SELECT condition_no, liability_ref, created_ts, country_code, reserve_amount, approved_flag
		FROM qnm.emea_liability_condition WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityConditionByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCondition
	for rows.Next() {
		var r EmeaLiabilityCondition
		if err := rows.Scan(&r.ConditionNo, &r.LiabilityRef, &r.CreatedTs, &r.CountryCode, &r.ReserveAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

