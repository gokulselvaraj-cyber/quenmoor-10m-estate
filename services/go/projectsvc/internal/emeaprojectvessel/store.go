// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectVesselByVesselNo returns every emea project vessel matching the vessel no.
func (s *Store) FindEmeaProjectVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaProjectVessel, error) {
	const q = `SELECT vessel_no, project_ref, cancelled_flag, status_code, cargo_class, quantity
		FROM qnm.emea_project_vessel WHERE vessel_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectVessel
	for rows.Next() {
		var r EmeaProjectVessel
		if err := rows.Scan(&r.VesselNo, &r.ProjectRef, &r.CancelledFlag, &r.StatusCode, &r.CargoClass, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectVesselWithinLimit4 flags emea project vessel when the surveyor report arrives.
func IsEmeaProjectVesselWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectVesselByEffectiveDate returns every emea project vessel matching the effective date.
func (s *Store) FindEmeaProjectVesselByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaProjectVessel, error) {
	const q = `SELECT vessel_no, project_ref, cancelled_flag, status_code, cargo_class, quantity
		FROM qnm.emea_project_vessel WHERE effective_date = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectVesselByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectVessel
	for rows.Next() {
		var r EmeaProjectVessel
		if err := rows.Scan(&r.VesselNo, &r.ProjectRef, &r.CancelledFlag, &r.StatusCode, &r.CargoClass, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectVesselByProjectRef returns every emea project vessel matching the project ref.
func (s *Store) FindEmeaProjectVesselByProjectRef(ctx context.Context, projectRef string) ([]EmeaProjectVessel, error) {
	const q = `SELECT vessel_no, project_ref, cancelled_flag, status_code, cargo_class, quantity
		FROM qnm.emea_project_vessel WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectVesselByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectVessel
	for rows.Next() {
		var r EmeaProjectVessel
		if err := rows.Scan(&r.VesselNo, &r.ProjectRef, &r.CancelledFlag, &r.StatusCode, &r.CargoClass, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectVesselWithinTolerance enriches emea project vessel for the monthly bordereau.
func IsEmeaProjectVesselWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaProjectVesselByGrossWeightKg returns every emea project vessel matching the gross weight kg.
func (s *Store) FindEmeaProjectVesselByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaProjectVessel, error) {
	const q = `SELECT vessel_no, project_ref, cancelled_flag, status_code, cargo_class, quantity
		FROM qnm.emea_project_vessel WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectVesselByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectVessel
	for rows.Next() {
		var r EmeaProjectVessel
		if err := rows.Scan(&r.VesselNo, &r.ProjectRef, &r.CancelledFlag, &r.StatusCode, &r.CargoClass, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

