// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetPolicyByPolicyNo returns every emea fleet policy matching the policy no.
func (s *Store) FindEmeaFleetPolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaFleetPolicy, error) {
	const q = `SELECT policy_no, fleet_ref, line_count, cargo_class, broker_ref, deductible_amount
		FROM qnm.emea_fleet_policy WHERE policy_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPolicy
	for rows.Next() {
		var r EmeaFleetPolicy
		if err := rows.Scan(&r.PolicyNo, &r.FleetRef, &r.LineCount, &r.CargoClass, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetPolicyWithinAuthority3 enriches emea fleet policy before it reaches the ledger.
func IsEmeaFleetPolicyWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaFleetPolicyBySurveyorRef returns every emea fleet policy matching the surveyor ref.
func (s *Store) FindEmeaFleetPolicyBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaFleetPolicy, error) {
	const q = `SELECT policy_no, fleet_ref, line_count, cargo_class, broker_ref, deductible_amount
		FROM qnm.emea_fleet_policy WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPolicyBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPolicy
	for rows.Next() {
		var r EmeaFleetPolicy
		if err := rows.Scan(&r.PolicyNo, &r.FleetRef, &r.LineCount, &r.CargoClass, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetPolicyByPerilCode returns every emea fleet policy matching the peril code.
func (s *Store) FindEmeaFleetPolicyByPerilCode(ctx context.Context, perilCode string) ([]EmeaFleetPolicy, error) {
	const q = `SELECT policy_no, fleet_ref, line_count, cargo_class, broker_ref, deductible_amount
		FROM qnm.emea_fleet_policy WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPolicyByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPolicy
	for rows.Next() {
		var r EmeaFleetPolicy
		if err := rows.Scan(&r.PolicyNo, &r.FleetRef, &r.LineCount, &r.CargoClass, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetPolicyWithinAuthority4 allocates emea fleet policy for the claims handler queue.
func IsEmeaFleetPolicyWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaFleetPolicyByPolicyNo2 returns every emea fleet policy matching the policy no.
func (s *Store) FindEmeaFleetPolicyByPolicyNo2(ctx context.Context, policyNo string) ([]EmeaFleetPolicy, error) {
	const q = `SELECT policy_no, fleet_ref, line_count, cargo_class, broker_ref, deductible_amount
		FROM qnm.emea_fleet_policy WHERE policy_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPolicyByPolicyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPolicy
	for rows.Next() {
		var r EmeaFleetPolicy
		if err := rows.Scan(&r.PolicyNo, &r.FleetRef, &r.LineCount, &r.CargoClass, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetPolicyBySurveyorRef2 returns every emea fleet policy matching the surveyor ref.
func (s *Store) FindEmeaFleetPolicyBySurveyorRef2(ctx context.Context, surveyorRef string) ([]EmeaFleetPolicy, error) {
	const q = `SELECT policy_no, fleet_ref, line_count, cargo_class, broker_ref, deductible_amount
		FROM qnm.emea_fleet_policy WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPolicyBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPolicy
	for rows.Next() {
		var r EmeaFleetPolicy
		if err := rows.Scan(&r.PolicyNo, &r.FleetRef, &r.LineCount, &r.CargoClass, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetPolicyByReserveAmount returns every emea fleet policy matching the reserve amount.
func (s *Store) FindEmeaFleetPolicyByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaFleetPolicy, error) {
	const q = `SELECT policy_no, fleet_ref, line_count, cargo_class, broker_ref, deductible_amount
		FROM qnm.emea_fleet_policy WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPolicyByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPolicy
	for rows.Next() {
		var r EmeaFleetPolicy
		if err := rows.Scan(&r.PolicyNo, &r.FleetRef, &r.LineCount, &r.CargoClass, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

