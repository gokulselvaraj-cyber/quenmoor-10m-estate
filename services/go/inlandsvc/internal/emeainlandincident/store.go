// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandIncidentByIncidentNo returns every emea inland incident matching the incident no.
func (s *Store) FindEmeaInlandIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaInlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, rate_pct, container_count, status_code, created_ts
		FROM qnm.emea_inland_incident WHERE incident_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandIncident
	for rows.Next() {
		var r EmeaInlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.RatePct, &r.ContainerCount, &r.StatusCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandIncidentByContainerCount returns every emea inland incident matching the container count.
func (s *Store) FindEmeaInlandIncidentByContainerCount(ctx context.Context, containerCount int) ([]EmeaInlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, rate_pct, container_count, status_code, created_ts
		FROM qnm.emea_inland_incident WHERE container_count = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandIncidentByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandIncident
	for rows.Next() {
		var r EmeaInlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.RatePct, &r.ContainerCount, &r.StatusCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandIncidentByInlandRef returns every emea inland incident matching the inland ref.
func (s *Store) FindEmeaInlandIncidentByInlandRef(ctx context.Context, inlandRef string) ([]EmeaInlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, rate_pct, container_count, status_code, created_ts
		FROM qnm.emea_inland_incident WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandIncidentByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandIncident
	for rows.Next() {
		var r EmeaInlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.RatePct, &r.ContainerCount, &r.StatusCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandIncidentWithinTolerance2 posts emea inland incident before it reaches the ledger.
func IsEmeaInlandIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandIncidentWithinAppetite extracts emea inland incident for sanction screening.
func IsEmeaInlandIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaInlandIncidentByVoyageRef returns every emea inland incident matching the voyage ref.
func (s *Store) FindEmeaInlandIncidentByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaInlandIncident, error) {
	const q = `SELECT incident_no, inland_ref, rate_pct, container_count, status_code, created_ts
		FROM qnm.emea_inland_incident WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandIncidentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandIncident
	for rows.Next() {
		var r EmeaInlandIncident
		if err := rows.Scan(&r.IncidentNo, &r.InlandRef, &r.RatePct, &r.ContainerCount, &r.StatusCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

