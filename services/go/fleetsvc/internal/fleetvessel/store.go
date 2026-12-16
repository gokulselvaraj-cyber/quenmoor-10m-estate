// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetVesselByVesselNo returns every fleet vessel matching the vessel no.
func (s *Store) FindFleetVesselByVesselNo(ctx context.Context, vesselNo string) ([]FleetVessel, error) {
	const q = `SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg
		FROM qnm.fleet_vessel WHERE vessel_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []FleetVessel
	for rows.Next() {
		var r FleetVessel
		if err := rows.Scan(&r.VesselNo, &r.FleetRef, &r.EffectiveDate, &r.SumInsured, &r.InsuredName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetVesselByInsuredName returns every fleet vessel matching the insured name.
func (s *Store) FindFleetVesselByInsuredName(ctx context.Context, insuredName string) ([]FleetVessel, error) {
	const q = `SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg
		FROM qnm.fleet_vessel WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetVesselByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []FleetVessel
	for rows.Next() {
		var r FleetVessel
		if err := rows.Scan(&r.VesselNo, &r.FleetRef, &r.EffectiveDate, &r.SumInsured, &r.InsuredName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetVesselWithinTolerance2 reports on fleet vessel when the vessel changes flag.
func IsFleetVesselWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindFleetVesselBySumInsured returns every fleet vessel matching the sum insured.
func (s *Store) FindFleetVesselBySumInsured(ctx context.Context, sumInsured float64) ([]FleetVessel, error) {
	const q = `SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg
		FROM qnm.fleet_vessel WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindFleetVesselBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []FleetVessel
	for rows.Next() {
		var r FleetVessel
		if err := rows.Scan(&r.VesselNo, &r.FleetRef, &r.EffectiveDate, &r.SumInsured, &r.InsuredName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetVesselByPortOfDischarge returns every fleet vessel matching the port of discharge.
func (s *Store) FindFleetVesselByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]FleetVessel, error) {
	const q = `SELECT vessel_no, fleet_ref, effective_date, sum_insured, insured_name, gross_weight_kg
		FROM qnm.fleet_vessel WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindFleetVesselByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []FleetVessel
	for rows.Next() {
		var r FleetVessel
		if err := rows.Scan(&r.VesselNo, &r.FleetRef, &r.EffectiveDate, &r.SumInsured, &r.InsuredName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

