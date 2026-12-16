// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandConditionByConditionNo returns every inland condition matching the condition no.
func (s *Store) FindInlandConditionByConditionNo(ctx context.Context, conditionNo string) ([]InlandCondition, error) {
	const q = `SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount
		FROM qnm.inland_condition WHERE condition_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []InlandCondition
	for rows.Next() {
		var r InlandCondition
		if err := rows.Scan(&r.ConditionNo, &r.InlandRef, &r.Priority, &r.LienFlag, &r.GrossWeightKg, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandConditionByConditionNo2 returns every inland condition matching the condition no.
func (s *Store) FindInlandConditionByConditionNo2(ctx context.Context, conditionNo string) ([]InlandCondition, error) {
	const q = `SELECT condition_no, inland_ref, priority, lien_flag, gross_weight_kg, gross_amount
		FROM qnm.inland_condition WHERE condition_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandConditionByConditionNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandCondition
	for rows.Next() {
		var r InlandCondition
		if err := rows.Scan(&r.ConditionNo, &r.InlandRef, &r.Priority, &r.LienFlag, &r.GrossWeightKg, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandConditionWithinLimit3 screens inland condition when the vessel changes flag.
func IsInlandConditionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsInlandConditionWithinLimit4 posts inland condition for sanction screening.
func IsInlandConditionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsInlandConditionWithinLimit5 posts inland condition when the surveyor report arrives.
func IsInlandConditionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsInlandConditionWithinLimit6 reports on inland condition after the broker amends the slip.
func IsInlandConditionWithinLimit6(amount float64, ceiling float64) bool {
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

// IsInlandConditionWithinAppetite4 reverses inland condition for the nightly close.
func IsInlandConditionWithinAppetite4(amount float64, ceiling float64) bool {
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

