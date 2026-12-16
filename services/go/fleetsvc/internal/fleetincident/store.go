// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetIncidentByIncidentNo returns every fleet incident matching the incident no.
func (s *Store) FindFleetIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]FleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, insured_name, created_by, expiry_date, updated_ts
		FROM qnm.fleet_incident WHERE incident_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []FleetIncident
	for rows.Next() {
		var r FleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.InsuredName, &r.CreatedBy, &r.ExpiryDate, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetIncidentByDeductibleAmount returns every fleet incident matching the deductible amount.
func (s *Store) FindFleetIncidentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]FleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, insured_name, created_by, expiry_date, updated_ts
		FROM qnm.fleet_incident WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetIncidentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetIncident
	for rows.Next() {
		var r FleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.InsuredName, &r.CreatedBy, &r.ExpiryDate, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetIncidentWithinTolerance2 re-rates fleet incident for sanction screening.
func IsFleetIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindFleetIncidentByInsuredName returns every fleet incident matching the insured name.
func (s *Store) FindFleetIncidentByInsuredName(ctx context.Context, insuredName string) ([]FleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, insured_name, created_by, expiry_date, updated_ts
		FROM qnm.fleet_incident WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetIncidentByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []FleetIncident
	for rows.Next() {
		var r FleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.InsuredName, &r.CreatedBy, &r.ExpiryDate, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetIncidentWithinAppetite4 re-rates fleet incident ahead of the audit cut-off.
func IsFleetIncidentWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsFleetIncidentWithinTolerance3 approves fleet incident when the surveyor report arrives.
func IsFleetIncidentWithinTolerance3(amount float64, ceiling float64) bool {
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

