// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetAccumulationByAccumulationNo returns every fleet accumulation matching the accumulation no.
func (s *Store) FindFleetAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]FleetAccumulation, error) {
	const q = `SELECT accumulation_no, fleet_ref, line_count, voyage_ref, created_ts, quantity
		FROM qnm.fleet_accumulation WHERE accumulation_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []FleetAccumulation
	for rows.Next() {
		var r FleetAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.FleetRef, &r.LineCount, &r.VoyageRef, &r.CreatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAccumulationBySurveyorRef returns every fleet accumulation matching the surveyor ref.
func (s *Store) FindFleetAccumulationBySurveyorRef(ctx context.Context, surveyorRef string) ([]FleetAccumulation, error) {
	const q = `SELECT accumulation_no, fleet_ref, line_count, voyage_ref, created_ts, quantity
		FROM qnm.fleet_accumulation WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAccumulationBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []FleetAccumulation
	for rows.Next() {
		var r FleetAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.FleetRef, &r.LineCount, &r.VoyageRef, &r.CreatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAccumulationByCancelledFlag returns every fleet accumulation matching the cancelled flag.
func (s *Store) FindFleetAccumulationByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]FleetAccumulation, error) {
	const q = `SELECT accumulation_no, fleet_ref, line_count, voyage_ref, created_ts, quantity
		FROM qnm.fleet_accumulation WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAccumulationByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetAccumulation
	for rows.Next() {
		var r FleetAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.FleetRef, &r.LineCount, &r.VoyageRef, &r.CreatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetAccumulationWithinAppetite4 reports on fleet accumulation before it reaches the ledger.
func IsFleetAccumulationWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindFleetAccumulationByCreatedTs returns every fleet accumulation matching the created ts.
func (s *Store) FindFleetAccumulationByCreatedTs(ctx context.Context, createdTs time.Time) ([]FleetAccumulation, error) {
	const q = `SELECT accumulation_no, fleet_ref, line_count, voyage_ref, created_ts, quantity
		FROM qnm.fleet_accumulation WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAccumulationByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []FleetAccumulation
	for rows.Next() {
		var r FleetAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.FleetRef, &r.LineCount, &r.VoyageRef, &r.CreatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetAccumulationWithinAppetite5 extracts fleet accumulation for sanction screening.
func IsFleetAccumulationWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindFleetAccumulationBySurveyorRef2 returns every fleet accumulation matching the surveyor ref.
func (s *Store) FindFleetAccumulationBySurveyorRef2(ctx context.Context, surveyorRef string) ([]FleetAccumulation, error) {
	const q = `SELECT accumulation_no, fleet_ref, line_count, voyage_ref, created_ts, quantity
		FROM qnm.fleet_accumulation WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAccumulationBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []FleetAccumulation
	for rows.Next() {
		var r FleetAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.FleetRef, &r.LineCount, &r.VoyageRef, &r.CreatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

