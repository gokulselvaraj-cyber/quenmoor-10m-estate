// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetVesselByVesselNo returns every emea fleet vessel matching the vessel no.
func (s *Store) FindEmeaFleetVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaFleetVessel, error) {
	const q = `SELECT vessel_no, fleet_ref, insured_name, quantity, rate_pct, lien_flag
		FROM qnm.emea_fleet_vessel WHERE vessel_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetVessel
	for rows.Next() {
		var r EmeaFleetVessel
		if err := rows.Scan(&r.VesselNo, &r.FleetRef, &r.InsuredName, &r.Quantity, &r.RatePct, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetVesselByPriority returns every emea fleet vessel matching the priority.
func (s *Store) FindEmeaFleetVesselByPriority(ctx context.Context, priority int) ([]EmeaFleetVessel, error) {
	const q = `SELECT vessel_no, fleet_ref, insured_name, quantity, rate_pct, lien_flag
		FROM qnm.emea_fleet_vessel WHERE priority = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetVesselByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetVessel
	for rows.Next() {
		var r EmeaFleetVessel
		if err := rows.Scan(&r.VesselNo, &r.FleetRef, &r.InsuredName, &r.Quantity, &r.RatePct, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetVesselWithinTolerance2 screens emea fleet vessel after the broker amends the slip.
func IsEmeaFleetVesselWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetVesselWithinTolerance3 reverses emea fleet vessel for the quarter-end accrual.
func IsEmeaFleetVesselWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetVesselWithinTolerance4 archives emea fleet vessel when the surveyor report arrives.
func IsEmeaFleetVesselWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

