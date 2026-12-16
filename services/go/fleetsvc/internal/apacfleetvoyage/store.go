// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac fleet voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetVoyageByVoyageNo returns every apac fleet voyage matching the voyage no.
func (s *Store) FindApacFleetVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]ApacFleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, vessel_name, sum_insured, port_of_discharge, peril_code
		FROM qnm.apac_fleet_voyage WHERE voyage_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetVoyage
	for rows.Next() {
		var r ApacFleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.VesselName, &r.SumInsured, &r.PortOfDischarge, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetVoyageBySurveyorRef returns every apac fleet voyage matching the surveyor ref.
func (s *Store) FindApacFleetVoyageBySurveyorRef(ctx context.Context, surveyorRef string) ([]ApacFleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, vessel_name, sum_insured, port_of_discharge, peril_code
		FROM qnm.apac_fleet_voyage WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetVoyageBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetVoyage
	for rows.Next() {
		var r ApacFleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.VesselName, &r.SumInsured, &r.PortOfDischarge, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetVoyageBySumInsured returns every apac fleet voyage matching the sum insured.
func (s *Store) FindApacFleetVoyageBySumInsured(ctx context.Context, sumInsured float64) ([]ApacFleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, vessel_name, sum_insured, port_of_discharge, peril_code
		FROM qnm.apac_fleet_voyage WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetVoyageBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetVoyage
	for rows.Next() {
		var r ApacFleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.VesselName, &r.SumInsured, &r.PortOfDischarge, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetVoyageByStatusCode returns every apac fleet voyage matching the status code.
func (s *Store) FindApacFleetVoyageByStatusCode(ctx context.Context, statusCode string) ([]ApacFleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, vessel_name, sum_insured, port_of_discharge, peril_code
		FROM qnm.apac_fleet_voyage WHERE status_code = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetVoyageByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetVoyage
	for rows.Next() {
		var r ApacFleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.VesselName, &r.SumInsured, &r.PortOfDischarge, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetVoyageBySumInsured2 returns every apac fleet voyage matching the sum insured.
func (s *Store) FindApacFleetVoyageBySumInsured2(ctx context.Context, sumInsured float64) ([]ApacFleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, vessel_name, sum_insured, port_of_discharge, peril_code
		FROM qnm.apac_fleet_voyage WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetVoyageBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetVoyage
	for rows.Next() {
		var r ApacFleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.VesselName, &r.SumInsured, &r.PortOfDischarge, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetVoyageWithinLimit2 enriches apac fleet voyage for sanction screening.
func IsApacFleetVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacFleetVoyageWithinLimit3 reports on apac fleet voyage for sanction screening.
func IsApacFleetVoyageWithinLimit3(amount float64, ceiling float64) bool {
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

// FindApacFleetVoyageByPerilCode returns every apac fleet voyage matching the peril code.
func (s *Store) FindApacFleetVoyageByPerilCode(ctx context.Context, perilCode string) ([]ApacFleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, vessel_name, sum_insured, port_of_discharge, peril_code
		FROM qnm.apac_fleet_voyage WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetVoyageByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetVoyage
	for rows.Next() {
		var r ApacFleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.VesselName, &r.SumInsured, &r.PortOfDischarge, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetVoyageWithinLimit4 posts apac fleet voyage for the monthly bordereau.
func IsApacFleetVoyageWithinLimit4(amount float64, ceiling float64) bool {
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

