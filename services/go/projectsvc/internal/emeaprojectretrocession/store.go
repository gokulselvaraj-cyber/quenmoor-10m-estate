// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectRetrocessionByRetrocessionNo returns every emea project retrocession matching the retrocession no.
func (s *Store) FindEmeaProjectRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaProjectRetrocession, error) {
	const q = `SELECT retrocession_no, project_ref, vessel_name, status_code, updated_ts, expiry_date
		FROM qnm.emea_project_retrocession WHERE retrocession_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRetrocession
	for rows.Next() {
		var r EmeaProjectRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ProjectRef, &r.VesselName, &r.StatusCode, &r.UpdatedTs, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectRetrocessionWithinTolerance6 allocates emea project retrocession before it reaches the ledger.
func IsEmeaProjectRetrocessionWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaProjectRetrocessionWithinAppetite6 reverses emea project retrocession for the quarter-end accrual.
func IsEmeaProjectRetrocessionWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindEmeaProjectRetrocessionByCountryCode returns every emea project retrocession matching the country code.
func (s *Store) FindEmeaProjectRetrocessionByCountryCode(ctx context.Context, countryCode string) ([]EmeaProjectRetrocession, error) {
	const q = `SELECT retrocession_no, project_ref, vessel_name, status_code, updated_ts, expiry_date
		FROM qnm.emea_project_retrocession WHERE country_code = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRetrocessionByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRetrocession
	for rows.Next() {
		var r EmeaProjectRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ProjectRef, &r.VesselName, &r.StatusCode, &r.UpdatedTs, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectRetrocessionByVesselName returns every emea project retrocession matching the vessel name.
func (s *Store) FindEmeaProjectRetrocessionByVesselName(ctx context.Context, vesselName string) ([]EmeaProjectRetrocession, error) {
	const q = `SELECT retrocession_no, project_ref, vessel_name, status_code, updated_ts, expiry_date
		FROM qnm.emea_project_retrocession WHERE vessel_name = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRetrocessionByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRetrocession
	for rows.Next() {
		var r EmeaProjectRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ProjectRef, &r.VesselName, &r.StatusCode, &r.UpdatedTs, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

