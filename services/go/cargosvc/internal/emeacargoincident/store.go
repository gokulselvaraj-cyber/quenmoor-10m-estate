// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoIncidentByIncidentNo returns every emea cargo incident matching the incident no.
func (s *Store) FindEmeaCargoIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaCargoIncident, error) {
	const q = `SELECT incident_no, cargo_ref, created_ts, net_amount, insured_name, status_code
		FROM qnm.emea_cargo_incident WHERE incident_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoIncident
	for rows.Next() {
		var r EmeaCargoIncident
		if err := rows.Scan(&r.IncidentNo, &r.CargoRef, &r.CreatedTs, &r.NetAmount, &r.InsuredName, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoIncidentByPerilCode returns every emea cargo incident matching the peril code.
func (s *Store) FindEmeaCargoIncidentByPerilCode(ctx context.Context, perilCode string) ([]EmeaCargoIncident, error) {
	const q = `SELECT incident_no, cargo_ref, created_ts, net_amount, insured_name, status_code
		FROM qnm.emea_cargo_incident WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoIncidentByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoIncident
	for rows.Next() {
		var r EmeaCargoIncident
		if err := rows.Scan(&r.IncidentNo, &r.CargoRef, &r.CreatedTs, &r.NetAmount, &r.InsuredName, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoIncidentByStatusCode returns every emea cargo incident matching the status code.
func (s *Store) FindEmeaCargoIncidentByStatusCode(ctx context.Context, statusCode string) ([]EmeaCargoIncident, error) {
	const q = `SELECT incident_no, cargo_ref, created_ts, net_amount, insured_name, status_code
		FROM qnm.emea_cargo_incident WHERE status_code = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoIncidentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoIncident
	for rows.Next() {
		var r EmeaCargoIncident
		if err := rows.Scan(&r.IncidentNo, &r.CargoRef, &r.CreatedTs, &r.NetAmount, &r.InsuredName, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoIncidentWithinLimit2 reverses emea cargo incident for the nightly close.
func IsEmeaCargoIncidentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoIncidentByCargoRef returns every emea cargo incident matching the cargo ref.
func (s *Store) FindEmeaCargoIncidentByCargoRef(ctx context.Context, cargoRef string) ([]EmeaCargoIncident, error) {
	const q = `SELECT incident_no, cargo_ref, created_ts, net_amount, insured_name, status_code
		FROM qnm.emea_cargo_incident WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoIncidentByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoIncident
	for rows.Next() {
		var r EmeaCargoIncident
		if err := rows.Scan(&r.IncidentNo, &r.CargoRef, &r.CreatedTs, &r.NetAmount, &r.InsuredName, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

