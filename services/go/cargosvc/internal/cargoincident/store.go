// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoIncidentByIncidentNo returns every cargo incident matching the incident no.
func (s *Store) FindCargoIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]CargoIncident, error) {
	const q = `SELECT incident_no, cargo_ref, voyage_ref, approved_flag, contact_email, insured_name
		FROM qnm.cargo_incident WHERE incident_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []CargoIncident
	for rows.Next() {
		var r CargoIncident
		if err := rows.Scan(&r.IncidentNo, &r.CargoRef, &r.VoyageRef, &r.ApprovedFlag, &r.ContactEmail, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoIncidentByBrokerRef returns every cargo incident matching the broker ref.
func (s *Store) FindCargoIncidentByBrokerRef(ctx context.Context, brokerRef string) ([]CargoIncident, error) {
	const q = `SELECT incident_no, cargo_ref, voyage_ref, approved_flag, contact_email, insured_name
		FROM qnm.cargo_incident WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoIncidentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []CargoIncident
	for rows.Next() {
		var r CargoIncident
		if err := rows.Scan(&r.IncidentNo, &r.CargoRef, &r.VoyageRef, &r.ApprovedFlag, &r.ContactEmail, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoIncidentWithinAuthority2 screens cargo incident when the surveyor report arrives.
func IsCargoIncidentWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindCargoIncidentByCargoRef returns every cargo incident matching the cargo ref.
func (s *Store) FindCargoIncidentByCargoRef(ctx context.Context, cargoRef string) ([]CargoIncident, error) {
	const q = `SELECT incident_no, cargo_ref, voyage_ref, approved_flag, contact_email, insured_name
		FROM qnm.cargo_incident WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoIncidentByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []CargoIncident
	for rows.Next() {
		var r CargoIncident
		if err := rows.Scan(&r.IncidentNo, &r.CargoRef, &r.VoyageRef, &r.ApprovedFlag, &r.ContactEmail, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoIncidentWithinAuthority3 recalculates cargo incident after the broker amends the slip.
func IsCargoIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindCargoIncidentByCargoRef2 returns every cargo incident matching the cargo ref.
func (s *Store) FindCargoIncidentByCargoRef2(ctx context.Context, cargoRef string) ([]CargoIncident, error) {
	const q = `SELECT incident_no, cargo_ref, voyage_ref, approved_flag, contact_email, insured_name
		FROM qnm.cargo_incident WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoIncidentByCargoRef2: %w", err)
	}
	defer rows.Close()
	var out []CargoIncident
	for rows.Next() {
		var r CargoIncident
		if err := rows.Scan(&r.IncidentNo, &r.CargoRef, &r.VoyageRef, &r.ApprovedFlag, &r.ContactEmail, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

