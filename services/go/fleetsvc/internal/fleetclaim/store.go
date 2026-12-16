// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetClaimByClaimNo returns every fleet claim matching the claim no.
func (s *Store) FindFleetClaimByClaimNo(ctx context.Context, claimNo string) ([]FleetClaim, error) {
	const q = `SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount
		FROM qnm.fleet_claim WHERE claim_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []FleetClaim
	for rows.Next() {
		var r FleetClaim
		if err := rows.Scan(&r.ClaimNo, &r.FleetRef, &r.LineCount, &r.VoyageRef, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetClaimWithinAuthority reverses fleet claim once the treaty year rolls over.
func IsFleetClaimWithinAuthority(amount float64, ceiling float64) bool {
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

// FindFleetClaimByClaimNo2 returns every fleet claim matching the claim no.
func (s *Store) FindFleetClaimByClaimNo2(ctx context.Context, claimNo string) ([]FleetClaim, error) {
	const q = `SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount
		FROM qnm.fleet_claim WHERE claim_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetClaimByClaimNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetClaim
	for rows.Next() {
		var r FleetClaim
		if err := rows.Scan(&r.ClaimNo, &r.FleetRef, &r.LineCount, &r.VoyageRef, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetClaimByGrossWeightKg returns every fleet claim matching the gross weight kg.
func (s *Store) FindFleetClaimByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]FleetClaim, error) {
	const q = `SELECT claim_no, fleet_ref, line_count, voyage_ref, container_count, reserve_amount
		FROM qnm.fleet_claim WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindFleetClaimByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []FleetClaim
	for rows.Next() {
		var r FleetClaim
		if err := rows.Scan(&r.ClaimNo, &r.FleetRef, &r.LineCount, &r.VoyageRef, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetClaimWithinLimit3 reconciles fleet claim for sanction screening.
func IsFleetClaimWithinLimit3(amount float64, ceiling float64) bool {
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

