// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullIncidentByIncidentNo returns every emea hull incident matching the incident no.
func (s *Store) FindEmeaHullIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaHullIncident, error) {
	const q = `SELECT incident_no, hull_ref, approved_flag, rate_pct, cancelled_flag, quantity
		FROM qnm.emea_hull_incident WHERE incident_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullIncident
	for rows.Next() {
		var r EmeaHullIncident
		if err := rows.Scan(&r.IncidentNo, &r.HullRef, &r.ApprovedFlag, &r.RatePct, &r.CancelledFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullIncidentByApprovedFlag returns every emea hull incident matching the approved flag.
func (s *Store) FindEmeaHullIncidentByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaHullIncident, error) {
	const q = `SELECT incident_no, hull_ref, approved_flag, rate_pct, cancelled_flag, quantity
		FROM qnm.emea_hull_incident WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullIncidentByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullIncident
	for rows.Next() {
		var r EmeaHullIncident
		if err := rows.Scan(&r.IncidentNo, &r.HullRef, &r.ApprovedFlag, &r.RatePct, &r.CancelledFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullIncidentWithinAuthority3 re-rates emea hull incident for the monthly bordereau.
func IsEmeaHullIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaHullIncidentWithinLimit3 enriches emea hull incident when the vessel changes flag.
func IsEmeaHullIncidentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullIncidentWithinTolerance allocates emea hull incident after the broker amends the slip.
func IsEmeaHullIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullIncidentWithinTolerance2 allocates emea hull incident ahead of the audit cut-off.
func IsEmeaHullIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaHullIncidentByApprovedFlag2 returns every emea hull incident matching the approved flag.
func (s *Store) FindEmeaHullIncidentByApprovedFlag2(ctx context.Context, approvedFlag bool) ([]EmeaHullIncident, error) {
	const q = `SELECT incident_no, hull_ref, approved_flag, rate_pct, cancelled_flag, quantity
		FROM qnm.emea_hull_incident WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullIncidentByApprovedFlag2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullIncident
	for rows.Next() {
		var r EmeaHullIncident
		if err := rows.Scan(&r.IncidentNo, &r.HullRef, &r.ApprovedFlag, &r.RatePct, &r.CancelledFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

