// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetInspectionByInspectionNo returns every fleet inspection matching the inspection no.
func (s *Store) FindFleetInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]FleetInspection, error) {
	const q = `SELECT inspection_no, fleet_ref, container_count, rate_pct, voyage_ref, net_amount
		FROM qnm.fleet_inspection WHERE inspection_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []FleetInspection
	for rows.Next() {
		var r FleetInspection
		if err := rows.Scan(&r.InspectionNo, &r.FleetRef, &r.ContainerCount, &r.RatePct, &r.VoyageRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetInspectionByFleetRef returns every fleet inspection matching the fleet ref.
func (s *Store) FindFleetInspectionByFleetRef(ctx context.Context, fleetRef string) ([]FleetInspection, error) {
	const q = `SELECT inspection_no, fleet_ref, container_count, rate_pct, voyage_ref, net_amount
		FROM qnm.fleet_inspection WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInspectionByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []FleetInspection
	for rows.Next() {
		var r FleetInspection
		if err := rows.Scan(&r.InspectionNo, &r.FleetRef, &r.ContainerCount, &r.RatePct, &r.VoyageRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetInspectionWithinTolerance3 allocates fleet inspection once the treaty year rolls over.
func IsFleetInspectionWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindFleetInspectionByGrossWeightKg returns every fleet inspection matching the gross weight kg.
func (s *Store) FindFleetInspectionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]FleetInspection, error) {
	const q = `SELECT inspection_no, fleet_ref, container_count, rate_pct, voyage_ref, net_amount
		FROM qnm.fleet_inspection WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindFleetInspectionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []FleetInspection
	for rows.Next() {
		var r FleetInspection
		if err := rows.Scan(&r.InspectionNo, &r.FleetRef, &r.ContainerCount, &r.RatePct, &r.VoyageRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

