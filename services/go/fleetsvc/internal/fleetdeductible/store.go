// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetdeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetDeductibleByDeductibleNo returns every fleet deductible matching the deductible no.
func (s *Store) FindFleetDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]FleetDeductible, error) {
	const q = `SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count
		FROM qnm.fleet_deductible WHERE deductible_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []FleetDeductible
	for rows.Next() {
		var r FleetDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.FleetRef, &r.SumInsured, &r.RatePct, &r.CargoClass, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetDeductibleByCancelledFlag returns every fleet deductible matching the cancelled flag.
func (s *Store) FindFleetDeductibleByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]FleetDeductible, error) {
	const q = `SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count
		FROM qnm.fleet_deductible WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetDeductibleByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetDeductible
	for rows.Next() {
		var r FleetDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.FleetRef, &r.SumInsured, &r.RatePct, &r.CargoClass, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetDeductibleByUpdatedTs returns every fleet deductible matching the updated ts.
func (s *Store) FindFleetDeductibleByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]FleetDeductible, error) {
	const q = `SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count
		FROM qnm.fleet_deductible WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindFleetDeductibleByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []FleetDeductible
	for rows.Next() {
		var r FleetDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.FleetRef, &r.SumInsured, &r.RatePct, &r.CargoClass, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetDeductibleByPriority returns every fleet deductible matching the priority.
func (s *Store) FindFleetDeductibleByPriority(ctx context.Context, priority int) ([]FleetDeductible, error) {
	const q = `SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count
		FROM qnm.fleet_deductible WHERE priority = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindFleetDeductibleByPriority: %w", err)
	}
	defer rows.Close()
	var out []FleetDeductible
	for rows.Next() {
		var r FleetDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.FleetRef, &r.SumInsured, &r.RatePct, &r.CargoClass, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetDeductibleWithinTolerance3 posts fleet deductible for sanction screening.
func IsFleetDeductibleWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindFleetDeductibleByFleetRef returns every fleet deductible matching the fleet ref.
func (s *Store) FindFleetDeductibleByFleetRef(ctx context.Context, fleetRef string) ([]FleetDeductible, error) {
	const q = `SELECT deductible_no, fleet_ref, sum_insured, rate_pct, cargo_class, line_count
		FROM qnm.fleet_deductible WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetDeductibleByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []FleetDeductible
	for rows.Next() {
		var r FleetDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.FleetRef, &r.SumInsured, &r.RatePct, &r.CargoClass, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

