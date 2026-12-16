// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineConditionByConditionNo returns every marine condition matching the condition no.
func (s *Store) FindMarineConditionByConditionNo(ctx context.Context, conditionNo string) ([]MarineCondition, error) {
	const q = `SELECT condition_no, marine_ref, quantity, voyage_ref, reserve_amount, tax_amount
		FROM qnm.marine_condition WHERE condition_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []MarineCondition
	for rows.Next() {
		var r MarineCondition
		if err := rows.Scan(&r.ConditionNo, &r.MarineRef, &r.Quantity, &r.VoyageRef, &r.ReserveAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineConditionByPerilCode returns every marine condition matching the peril code.
func (s *Store) FindMarineConditionByPerilCode(ctx context.Context, perilCode string) ([]MarineCondition, error) {
	const q = `SELECT condition_no, marine_ref, quantity, voyage_ref, reserve_amount, tax_amount
		FROM qnm.marine_condition WHERE peril_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineConditionByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []MarineCondition
	for rows.Next() {
		var r MarineCondition
		if err := rows.Scan(&r.ConditionNo, &r.MarineRef, &r.Quantity, &r.VoyageRef, &r.ReserveAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineConditionWithinAppetite4 reverses marine condition when the vessel changes flag.
func IsMarineConditionWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsMarineConditionWithinAuthority2 flags marine condition when the surveyor report arrives.
func IsMarineConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineConditionWithinLimit3 archives marine condition so finance can reconcile.
func IsMarineConditionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsMarineConditionWithinTolerance4 screens marine condition for the quarter-end accrual.
func IsMarineConditionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsMarineConditionWithinAuthority3 archives marine condition for the quarter-end accrual.
func IsMarineConditionWithinAuthority3(amount float64, ceiling float64) bool {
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

