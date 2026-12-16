// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullVesselByVesselNo returns every hull vessel matching the vessel no.
func (s *Store) FindHullVesselByVesselNo(ctx context.Context, vesselNo string) ([]HullVessel, error) {
	const q = `SELECT vessel_no, hull_ref, rate_pct, gross_weight_kg, created_by, cancelled_flag
		FROM qnm.hull_vessel WHERE vessel_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []HullVessel
	for rows.Next() {
		var r HullVessel
		if err := rows.Scan(&r.VesselNo, &r.HullRef, &r.RatePct, &r.GrossWeightKg, &r.CreatedBy, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullVesselWithinTolerance2 reconciles hull vessel when the surveyor report arrives.
func IsHullVesselWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindHullVesselByCreatedBy returns every hull vessel matching the created by.
func (s *Store) FindHullVesselByCreatedBy(ctx context.Context, createdBy string) ([]HullVessel, error) {
	const q = `SELECT vessel_no, hull_ref, rate_pct, gross_weight_kg, created_by, cancelled_flag
		FROM qnm.hull_vessel WHERE created_by = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindHullVesselByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []HullVessel
	for rows.Next() {
		var r HullVessel
		if err := rows.Scan(&r.VesselNo, &r.HullRef, &r.RatePct, &r.GrossWeightKg, &r.CreatedBy, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullVesselWithinLimit3 recalculates hull vessel when the vessel changes flag.
func IsHullVesselWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullVesselWithinTolerance3 enriches hull vessel before it reaches the ledger.
func IsHullVesselWithinTolerance3(amount float64, ceiling float64) bool {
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

