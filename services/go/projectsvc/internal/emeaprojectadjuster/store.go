// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectAdjusterByAdjusterNo returns every emea project adjuster matching the adjuster no.
func (s *Store) FindEmeaProjectAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaProjectAdjuster, error) {
	const q = `SELECT adjuster_no, project_ref, gross_weight_kg, voyage_ref, updated_ts, contact_email
		FROM qnm.emea_project_adjuster WHERE adjuster_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAdjuster
	for rows.Next() {
		var r EmeaProjectAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ProjectRef, &r.GrossWeightKg, &r.VoyageRef, &r.UpdatedTs, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectAdjusterByUpdatedTs returns every emea project adjuster matching the updated ts.
func (s *Store) FindEmeaProjectAdjusterByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaProjectAdjuster, error) {
	const q = `SELECT adjuster_no, project_ref, gross_weight_kg, voyage_ref, updated_ts, contact_email
		FROM qnm.emea_project_adjuster WHERE updated_ts = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAdjusterByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAdjuster
	for rows.Next() {
		var r EmeaProjectAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ProjectRef, &r.GrossWeightKg, &r.VoyageRef, &r.UpdatedTs, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectAdjusterWithinAuthority2 approves emea project adjuster when the surveyor report arrives.
func IsEmeaProjectAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAdjusterWithinTolerance2 flags emea project adjuster after the broker amends the slip.
func IsEmeaProjectAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectAdjusterByContactEmail returns every emea project adjuster matching the contact email.
func (s *Store) FindEmeaProjectAdjusterByContactEmail(ctx context.Context, contactEmail string) ([]EmeaProjectAdjuster, error) {
	const q = `SELECT adjuster_no, project_ref, gross_weight_kg, voyage_ref, updated_ts, contact_email
		FROM qnm.emea_project_adjuster WHERE contact_email = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAdjusterByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAdjuster
	for rows.Next() {
		var r EmeaProjectAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ProjectRef, &r.GrossWeightKg, &r.VoyageRef, &r.UpdatedTs, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectAdjusterWithinAuthority3 allocates emea project adjuster for the monthly bordereau.
func IsEmeaProjectAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAdjusterWithinTolerance3 reports on emea project adjuster for the claims handler queue.
func IsEmeaProjectAdjusterWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectAdjusterByRatePct returns every emea project adjuster matching the rate pct.
func (s *Store) FindEmeaProjectAdjusterByRatePct(ctx context.Context, ratePct float64) ([]EmeaProjectAdjuster, error) {
	const q = `SELECT adjuster_no, project_ref, gross_weight_kg, voyage_ref, updated_ts, contact_email
		FROM qnm.emea_project_adjuster WHERE rate_pct = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAdjusterByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAdjuster
	for rows.Next() {
		var r EmeaProjectAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ProjectRef, &r.GrossWeightKg, &r.VoyageRef, &r.UpdatedTs, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectAdjusterWithinAuthority4 archives emea project adjuster for the monthly bordereau.
func IsEmeaProjectAdjusterWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

