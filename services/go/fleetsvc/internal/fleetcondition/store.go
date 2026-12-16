// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetConditionByConditionNo returns every fleet condition matching the condition no.
func (s *Store) FindFleetConditionByConditionNo(ctx context.Context, conditionNo string) ([]FleetCondition, error) {
	const q = `SELECT condition_no, fleet_ref, effective_date, quantity, reserve_amount, voyage_ref
		FROM qnm.fleet_condition WHERE condition_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []FleetCondition
	for rows.Next() {
		var r FleetCondition
		if err := rows.Scan(&r.ConditionNo, &r.FleetRef, &r.EffectiveDate, &r.Quantity, &r.ReserveAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetConditionByVoyageRef returns every fleet condition matching the voyage ref.
func (s *Store) FindFleetConditionByVoyageRef(ctx context.Context, voyageRef string) ([]FleetCondition, error) {
	const q = `SELECT condition_no, fleet_ref, effective_date, quantity, reserve_amount, voyage_ref
		FROM qnm.fleet_condition WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetConditionByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []FleetCondition
	for rows.Next() {
		var r FleetCondition
		if err := rows.Scan(&r.ConditionNo, &r.FleetRef, &r.EffectiveDate, &r.Quantity, &r.ReserveAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetConditionByReserveAmount returns every fleet condition matching the reserve amount.
func (s *Store) FindFleetConditionByReserveAmount(ctx context.Context, reserveAmount float64) ([]FleetCondition, error) {
	const q = `SELECT condition_no, fleet_ref, effective_date, quantity, reserve_amount, voyage_ref
		FROM qnm.fleet_condition WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetConditionByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetCondition
	for rows.Next() {
		var r FleetCondition
		if err := rows.Scan(&r.ConditionNo, &r.FleetRef, &r.EffectiveDate, &r.Quantity, &r.ReserveAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetConditionWithinAuthority5 approves fleet condition for the monthly bordereau.
func IsFleetConditionWithinAuthority5(amount float64, ceiling float64) bool {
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

