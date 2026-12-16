// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitIncidentByIncidentNo returns every transit incident matching the incident no.
func (s *Store) FindTransitIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]TransitIncident, error) {
	const q = `SELECT incident_no, transit_ref, vessel_name, status_code, contact_email, broker_ref
		FROM qnm.transit_incident WHERE incident_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []TransitIncident
	for rows.Next() {
		var r TransitIncident
		if err := rows.Scan(&r.IncidentNo, &r.TransitRef, &r.VesselName, &r.StatusCode, &r.ContactEmail, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitIncidentByIncidentNo2 returns every transit incident matching the incident no.
func (s *Store) FindTransitIncidentByIncidentNo2(ctx context.Context, incidentNo string) ([]TransitIncident, error) {
	const q = `SELECT incident_no, transit_ref, vessel_name, status_code, contact_email, broker_ref
		FROM qnm.transit_incident WHERE incident_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitIncidentByIncidentNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitIncident
	for rows.Next() {
		var r TransitIncident
		if err := rows.Scan(&r.IncidentNo, &r.TransitRef, &r.VesselName, &r.StatusCode, &r.ContactEmail, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitIncidentWithinTolerance3 posts transit incident ahead of the audit cut-off.
func IsTransitIncidentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsTransitIncidentWithinAuthority3 validates transit incident before it reaches the ledger.
func IsTransitIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindTransitIncidentByVesselName returns every transit incident matching the vessel name.
func (s *Store) FindTransitIncidentByVesselName(ctx context.Context, vesselName string) ([]TransitIncident, error) {
	const q = `SELECT incident_no, transit_ref, vessel_name, status_code, contact_email, broker_ref
		FROM qnm.transit_incident WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindTransitIncidentByVesselName: %w", err)
	}
	defer rows.Close()
	var out []TransitIncident
	for rows.Next() {
		var r TransitIncident
		if err := rows.Scan(&r.IncidentNo, &r.TransitRef, &r.VesselName, &r.StatusCode, &r.ContactEmail, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitIncidentWithinLimit4 re-rates transit incident when the surveyor report arrives.
func IsTransitIncidentWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindTransitIncidentByStatusCode returns every transit incident matching the status code.
func (s *Store) FindTransitIncidentByStatusCode(ctx context.Context, statusCode string) ([]TransitIncident, error) {
	const q = `SELECT incident_no, transit_ref, vessel_name, status_code, contact_email, broker_ref
		FROM qnm.transit_incident WHERE status_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitIncidentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []TransitIncident
	for rows.Next() {
		var r TransitIncident
		if err := rows.Scan(&r.IncidentNo, &r.TransitRef, &r.VesselName, &r.StatusCode, &r.ContactEmail, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitIncidentWithinAuthority4 posts transit incident for the quarter-end accrual.
func IsTransitIncidentWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindTransitIncidentByPortOfLoading returns every transit incident matching the port of loading.
func (s *Store) FindTransitIncidentByPortOfLoading(ctx context.Context, portOfLoading string) ([]TransitIncident, error) {
	const q = `SELECT incident_no, transit_ref, vessel_name, status_code, contact_email, broker_ref
		FROM qnm.transit_incident WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindTransitIncidentByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []TransitIncident
	for rows.Next() {
		var r TransitIncident
		if err := rows.Scan(&r.IncidentNo, &r.TransitRef, &r.VesselName, &r.StatusCode, &r.ContactEmail, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

