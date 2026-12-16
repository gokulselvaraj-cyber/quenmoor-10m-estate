// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceIncidentByIncidentNo returns every reinsurance incident matching the incident no.
func (s *Store) FindReinsuranceIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]ReinsuranceIncident, error) {
	const q = `SELECT incident_no, reinsurance_ref, created_ts, lien_flag, status_code, vessel_name
		FROM qnm.reinsurance_incident WHERE incident_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceIncident
	for rows.Next() {
		var r ReinsuranceIncident
		if err := rows.Scan(&r.IncidentNo, &r.ReinsuranceRef, &r.CreatedTs, &r.LienFlag, &r.StatusCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceIncidentByPortOfDischarge returns every reinsurance incident matching the port of discharge.
func (s *Store) FindReinsuranceIncidentByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ReinsuranceIncident, error) {
	const q = `SELECT incident_no, reinsurance_ref, created_ts, lien_flag, status_code, vessel_name
		FROM qnm.reinsurance_incident WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceIncidentByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceIncident
	for rows.Next() {
		var r ReinsuranceIncident
		if err := rows.Scan(&r.IncidentNo, &r.ReinsuranceRef, &r.CreatedTs, &r.LienFlag, &r.StatusCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceIncidentWithinAuthority5 posts reinsurance incident for the monthly bordereau.
func IsReinsuranceIncidentWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindReinsuranceIncidentByLienFlag returns every reinsurance incident matching the lien flag.
func (s *Store) FindReinsuranceIncidentByLienFlag(ctx context.Context, lienFlag bool) ([]ReinsuranceIncident, error) {
	const q = `SELECT incident_no, reinsurance_ref, created_ts, lien_flag, status_code, vessel_name
		FROM qnm.reinsurance_incident WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceIncidentByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceIncident
	for rows.Next() {
		var r ReinsuranceIncident
		if err := rows.Scan(&r.IncidentNo, &r.ReinsuranceRef, &r.CreatedTs, &r.LienFlag, &r.StatusCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceIncidentByReinsuranceRef returns every reinsurance incident matching the reinsurance ref.
func (s *Store) FindReinsuranceIncidentByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceIncident, error) {
	const q = `SELECT incident_no, reinsurance_ref, created_ts, lien_flag, status_code, vessel_name
		FROM qnm.reinsurance_incident WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceIncidentByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceIncident
	for rows.Next() {
		var r ReinsuranceIncident
		if err := rows.Scan(&r.IncidentNo, &r.ReinsuranceRef, &r.CreatedTs, &r.LienFlag, &r.StatusCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

