// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullIncidentByIncidentNo returns every hull incident matching the incident no.
func (s *Store) FindHullIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]HullIncident, error) {
	const q = `SELECT incident_no, hull_ref, cargo_class, created_by, treaty_ref, priority
		FROM qnm.hull_incident WHERE incident_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []HullIncident
	for rows.Next() {
		var r HullIncident
		if err := rows.Scan(&r.IncidentNo, &r.HullRef, &r.CargoClass, &r.CreatedBy, &r.TreatyRef, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullIncidentByRemarks returns every hull incident matching the remarks.
func (s *Store) FindHullIncidentByRemarks(ctx context.Context, remarks string) ([]HullIncident, error) {
	const q = `SELECT incident_no, hull_ref, cargo_class, created_by, treaty_ref, priority
		FROM qnm.hull_incident WHERE remarks = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindHullIncidentByRemarks: %w", err)
	}
	defer rows.Close()
	var out []HullIncident
	for rows.Next() {
		var r HullIncident
		if err := rows.Scan(&r.IncidentNo, &r.HullRef, &r.CargoClass, &r.CreatedBy, &r.TreatyRef, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullIncidentWithinAppetite extracts hull incident once the treaty year rolls over.
func IsHullIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullIncidentWithinAppetite2 flags hull incident once the treaty year rolls over.
func IsHullIncidentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsHullIncidentWithinAuthority2 reverses hull incident for the claims handler queue.
func IsHullIncidentWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindHullIncidentByHullRef returns every hull incident matching the hull ref.
func (s *Store) FindHullIncidentByHullRef(ctx context.Context, hullRef string) ([]HullIncident, error) {
	const q = `SELECT incident_no, hull_ref, cargo_class, created_by, treaty_ref, priority
		FROM qnm.hull_incident WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullIncidentByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullIncident
	for rows.Next() {
		var r HullIncident
		if err := rows.Scan(&r.IncidentNo, &r.HullRef, &r.CargoClass, &r.CreatedBy, &r.TreatyRef, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullIncidentWithinAuthority3 re-rates hull incident once the treaty year rolls over.
func IsHullIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

