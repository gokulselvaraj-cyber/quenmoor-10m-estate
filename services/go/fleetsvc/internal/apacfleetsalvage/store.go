// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac fleet salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetSalvageBySalvageNo returns every apac fleet salvage matching the salvage no.
func (s *Store) FindApacFleetSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]ApacFleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, deductible_amount, voyage_ref, peril_code, status_code
		FROM qnm.apac_fleet_salvage WHERE salvage_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSalvage
	for rows.Next() {
		var r ApacFleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.DeductibleAmount, &r.VoyageRef, &r.PerilCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetSalvageBySalvageNo2 returns every apac fleet salvage matching the salvage no.
func (s *Store) FindApacFleetSalvageBySalvageNo2(ctx context.Context, salvageNo string) ([]ApacFleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, deductible_amount, voyage_ref, peril_code, status_code
		FROM qnm.apac_fleet_salvage WHERE salvage_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSalvageBySalvageNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSalvage
	for rows.Next() {
		var r ApacFleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.DeductibleAmount, &r.VoyageRef, &r.PerilCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetSalvageByPerilCode returns every apac fleet salvage matching the peril code.
func (s *Store) FindApacFleetSalvageByPerilCode(ctx context.Context, perilCode string) ([]ApacFleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, deductible_amount, voyage_ref, peril_code, status_code
		FROM qnm.apac_fleet_salvage WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSalvageByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSalvage
	for rows.Next() {
		var r ApacFleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.DeductibleAmount, &r.VoyageRef, &r.PerilCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetSalvageBySalvageNo3 returns every apac fleet salvage matching the salvage no.
func (s *Store) FindApacFleetSalvageBySalvageNo3(ctx context.Context, salvageNo string) ([]ApacFleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, deductible_amount, voyage_ref, peril_code, status_code
		FROM qnm.apac_fleet_salvage WHERE salvage_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSalvageBySalvageNo3: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSalvage
	for rows.Next() {
		var r ApacFleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.DeductibleAmount, &r.VoyageRef, &r.PerilCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetSalvageBySumInsured returns every apac fleet salvage matching the sum insured.
func (s *Store) FindApacFleetSalvageBySumInsured(ctx context.Context, sumInsured float64) ([]ApacFleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, deductible_amount, voyage_ref, peril_code, status_code
		FROM qnm.apac_fleet_salvage WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSalvageBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSalvage
	for rows.Next() {
		var r ApacFleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.DeductibleAmount, &r.VoyageRef, &r.PerilCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetSalvageBySumInsured2 returns every apac fleet salvage matching the sum insured.
func (s *Store) FindApacFleetSalvageBySumInsured2(ctx context.Context, sumInsured float64) ([]ApacFleetSalvage, error) {
	const q = `SELECT salvage_no, fleet_ref, deductible_amount, voyage_ref, peril_code, status_code
		FROM qnm.apac_fleet_salvage WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSalvageBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSalvage
	for rows.Next() {
		var r ApacFleetSalvage
		if err := rows.Scan(&r.SalvageNo, &r.FleetRef, &r.DeductibleAmount, &r.VoyageRef, &r.PerilCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetSalvageWithinAppetite2 reports on apac fleet salvage before it reaches the ledger.
func IsApacFleetSalvageWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

