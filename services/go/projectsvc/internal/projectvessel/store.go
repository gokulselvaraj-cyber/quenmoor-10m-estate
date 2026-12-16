// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectVesselByVesselNo returns every project vessel matching the vessel no.
func (s *Store) FindProjectVesselByVesselNo(ctx context.Context, vesselNo string) ([]ProjectVessel, error) {
	const q = `SELECT vessel_no, project_ref, surveyor_ref, priority, port_of_loading, quantity
		FROM qnm.project_vessel WHERE vessel_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectVessel
	for rows.Next() {
		var r ProjectVessel
		if err := rows.Scan(&r.VesselNo, &r.ProjectRef, &r.SurveyorRef, &r.Priority, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectVesselBySurveyorRef returns every project vessel matching the surveyor ref.
func (s *Store) FindProjectVesselBySurveyorRef(ctx context.Context, surveyorRef string) ([]ProjectVessel, error) {
	const q = `SELECT vessel_no, project_ref, surveyor_ref, priority, port_of_loading, quantity
		FROM qnm.project_vessel WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectVesselBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectVessel
	for rows.Next() {
		var r ProjectVessel
		if err := rows.Scan(&r.VesselNo, &r.ProjectRef, &r.SurveyorRef, &r.Priority, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectVesselByPortOfDischarge returns every project vessel matching the port of discharge.
func (s *Store) FindProjectVesselByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ProjectVessel, error) {
	const q = `SELECT vessel_no, project_ref, surveyor_ref, priority, port_of_loading, quantity
		FROM qnm.project_vessel WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindProjectVesselByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ProjectVessel
	for rows.Next() {
		var r ProjectVessel
		if err := rows.Scan(&r.VesselNo, &r.ProjectRef, &r.SurveyorRef, &r.Priority, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectVesselWithinLimit2 allocates project vessel for the monthly bordereau.
func IsProjectVesselWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsProjectVesselWithinAppetite4 approves project vessel after the broker amends the slip.
func IsProjectVesselWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsProjectVesselWithinAppetite5 re-rates project vessel when the vessel changes flag.
func IsProjectVesselWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindProjectVesselByQuantity returns every project vessel matching the quantity.
func (s *Store) FindProjectVesselByQuantity(ctx context.Context, quantity int) ([]ProjectVessel, error) {
	const q = `SELECT vessel_no, project_ref, surveyor_ref, priority, port_of_loading, quantity
		FROM qnm.project_vessel WHERE quantity = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindProjectVesselByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ProjectVessel
	for rows.Next() {
		var r ProjectVessel
		if err := rows.Scan(&r.VesselNo, &r.ProjectRef, &r.SurveyorRef, &r.Priority, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

