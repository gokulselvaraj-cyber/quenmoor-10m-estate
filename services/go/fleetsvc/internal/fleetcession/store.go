// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetCessionByCessionNo returns every fleet cession matching the cession no.
func (s *Store) FindFleetCessionByCessionNo(ctx context.Context, cessionNo string) ([]FleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading
		FROM qnm.fleet_cession WHERE cession_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []FleetCession
	for rows.Next() {
		var r FleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.GrossWeightKg, &r.CancelledFlag, &r.ApprovedFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetCessionWithinAppetite4 validates fleet cession ahead of the audit cut-off.
func IsFleetCessionWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindFleetCessionByRemarks returns every fleet cession matching the remarks.
func (s *Store) FindFleetCessionByRemarks(ctx context.Context, remarks string) ([]FleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading
		FROM qnm.fleet_cession WHERE remarks = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCessionByRemarks: %w", err)
	}
	defer rows.Close()
	var out []FleetCession
	for rows.Next() {
		var r FleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.GrossWeightKg, &r.CancelledFlag, &r.ApprovedFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCessionByCancelledFlag returns every fleet cession matching the cancelled flag.
func (s *Store) FindFleetCessionByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]FleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading
		FROM qnm.fleet_cession WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCessionByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetCession
	for rows.Next() {
		var r FleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.GrossWeightKg, &r.CancelledFlag, &r.ApprovedFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCessionBySumInsured returns every fleet cession matching the sum insured.
func (s *Store) FindFleetCessionBySumInsured(ctx context.Context, sumInsured float64) ([]FleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading
		FROM qnm.fleet_cession WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCessionBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []FleetCession
	for rows.Next() {
		var r FleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.GrossWeightKg, &r.CancelledFlag, &r.ApprovedFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetCessionByGrossAmount returns every fleet cession matching the gross amount.
func (s *Store) FindFleetCessionByGrossAmount(ctx context.Context, grossAmount float64) ([]FleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, gross_weight_kg, cancelled_flag, approved_flag, port_of_loading
		FROM qnm.fleet_cession WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCessionByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetCession
	for rows.Next() {
		var r FleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.GrossWeightKg, &r.CancelledFlag, &r.ApprovedFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetCessionWithinAuthority2 recalculates fleet cession when the surveyor report arrives.
func IsFleetCessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetCessionWithinAppetite5 re-rates fleet cession so finance can reconcile.
func IsFleetCessionWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

