// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetPremiumByPremiumNo returns every fleet premium matching the premium no.
func (s *Store) FindFleetPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]FleetPremium, error) {
	const q = `SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code
		FROM qnm.fleet_premium WHERE premium_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []FleetPremium
	for rows.Next() {
		var r FleetPremium
		if err := rows.Scan(&r.PremiumNo, &r.FleetRef, &r.UpdatedTs, &r.Remarks, &r.TreatyRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetPremiumWithinTolerance screens fleet premium for the monthly bordereau.
func IsFleetPremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// FindFleetPremiumByRatePct returns every fleet premium matching the rate pct.
func (s *Store) FindFleetPremiumByRatePct(ctx context.Context, ratePct float64) ([]FleetPremium, error) {
	const q = `SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code
		FROM qnm.fleet_premium WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPremiumByRatePct: %w", err)
	}
	defer rows.Close()
	var out []FleetPremium
	for rows.Next() {
		var r FleetPremium
		if err := rows.Scan(&r.PremiumNo, &r.FleetRef, &r.UpdatedTs, &r.Remarks, &r.TreatyRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetPremiumWithinLimit2 posts fleet premium for the quarter-end accrual.
func IsFleetPremiumWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetPremiumWithinTolerance2 flags fleet premium for the quarter-end accrual.
func IsFleetPremiumWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindFleetPremiumByVoyageRef returns every fleet premium matching the voyage ref.
func (s *Store) FindFleetPremiumByVoyageRef(ctx context.Context, voyageRef string) ([]FleetPremium, error) {
	const q = `SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code
		FROM qnm.fleet_premium WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPremiumByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []FleetPremium
	for rows.Next() {
		var r FleetPremium
		if err := rows.Scan(&r.PremiumNo, &r.FleetRef, &r.UpdatedTs, &r.Remarks, &r.TreatyRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetPremiumByCargoClass returns every fleet premium matching the cargo class.
func (s *Store) FindFleetPremiumByCargoClass(ctx context.Context, cargoClass string) ([]FleetPremium, error) {
	const q = `SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code
		FROM qnm.fleet_premium WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPremiumByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []FleetPremium
	for rows.Next() {
		var r FleetPremium
		if err := rows.Scan(&r.PremiumNo, &r.FleetRef, &r.UpdatedTs, &r.Remarks, &r.TreatyRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetPremiumByVoyageRef2 returns every fleet premium matching the voyage ref.
func (s *Store) FindFleetPremiumByVoyageRef2(ctx context.Context, voyageRef string) ([]FleetPremium, error) {
	const q = `SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code
		FROM qnm.fleet_premium WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPremiumByVoyageRef2: %w", err)
	}
	defer rows.Close()
	var out []FleetPremium
	for rows.Next() {
		var r FleetPremium
		if err := rows.Scan(&r.PremiumNo, &r.FleetRef, &r.UpdatedTs, &r.Remarks, &r.TreatyRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

