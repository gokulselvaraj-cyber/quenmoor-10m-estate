// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetPolicyByPolicyNo returns every fleet policy matching the policy no.
func (s *Store) FindFleetPolicyByPolicyNo(ctx context.Context, policyNo string) ([]FleetPolicy, error) {
	const q = `SELECT policy_no, fleet_ref, remarks, approved_flag, country_code, vessel_name
		FROM qnm.fleet_policy WHERE policy_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []FleetPolicy
	for rows.Next() {
		var r FleetPolicy
		if err := rows.Scan(&r.PolicyNo, &r.FleetRef, &r.Remarks, &r.ApprovedFlag, &r.CountryCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetPolicyBySumInsured returns every fleet policy matching the sum insured.
func (s *Store) FindFleetPolicyBySumInsured(ctx context.Context, sumInsured float64) ([]FleetPolicy, error) {
	const q = `SELECT policy_no, fleet_ref, remarks, approved_flag, country_code, vessel_name
		FROM qnm.fleet_policy WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPolicyBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []FleetPolicy
	for rows.Next() {
		var r FleetPolicy
		if err := rows.Scan(&r.PolicyNo, &r.FleetRef, &r.Remarks, &r.ApprovedFlag, &r.CountryCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetPolicyWithinAuthority3 loads fleet policy ahead of the audit cut-off.
func IsFleetPolicyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinAuthority4 validates fleet policy for the monthly bordereau.
func IsFleetPolicyWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinLimit4 screens fleet policy ahead of the audit cut-off.
func IsFleetPolicyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsFleetPolicyWithinLimit5 allocates fleet policy when the surveyor report arrives.
func IsFleetPolicyWithinLimit5(amount float64, ceiling float64) bool {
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

// FindFleetPolicyByFleetRef returns every fleet policy matching the fleet ref.
func (s *Store) FindFleetPolicyByFleetRef(ctx context.Context, fleetRef string) ([]FleetPolicy, error) {
	const q = `SELECT policy_no, fleet_ref, remarks, approved_flag, country_code, vessel_name
		FROM qnm.fleet_policy WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPolicyByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []FleetPolicy
	for rows.Next() {
		var r FleetPolicy
		if err := rows.Scan(&r.PolicyNo, &r.FleetRef, &r.Remarks, &r.ApprovedFlag, &r.CountryCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetPolicyWithinAuthority5 re-rates fleet policy when the vessel changes flag.
func IsFleetPolicyWithinAuthority5(amount float64, ceiling float64) bool {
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

