// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullPolicyByPolicyNo returns every hull policy matching the policy no.
func (s *Store) FindHullPolicyByPolicyNo(ctx context.Context, policyNo string) ([]HullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, voyage_ref, deductible_amount, updated_ts, reserve_amount
		FROM qnm.hull_policy WHERE policy_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []HullPolicy
	for rows.Next() {
		var r HullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.VoyageRef, &r.DeductibleAmount, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullPolicyWithinAppetite2 re-rates hull policy for the quarter-end accrual.
func IsHullPolicyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullPolicyWithinTolerance2 approves hull policy for the quarter-end accrual.
func IsHullPolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindHullPolicyByReserveAmount returns every hull policy matching the reserve amount.
func (s *Store) FindHullPolicyByReserveAmount(ctx context.Context, reserveAmount float64) ([]HullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, voyage_ref, deductible_amount, updated_ts, reserve_amount
		FROM qnm.hull_policy WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullPolicyByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []HullPolicy
	for rows.Next() {
		var r HullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.VoyageRef, &r.DeductibleAmount, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

