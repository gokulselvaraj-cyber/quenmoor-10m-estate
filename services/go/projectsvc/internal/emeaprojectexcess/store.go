// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectExcessByExcessNo returns every emea project excess matching the excess no.
func (s *Store) FindEmeaProjectExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, vessel_name, deductible_amount, lien_flag, cancelled_flag
		FROM qnm.emea_project_excess WHERE excess_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExcess
	for rows.Next() {
		var r EmeaProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.VesselName, &r.DeductibleAmount, &r.LienFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectExcessWithinAuthority3 enriches emea project excess for the quarter-end accrual.
func IsEmeaProjectExcessWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectExcessByVesselName returns every emea project excess matching the vessel name.
func (s *Store) FindEmeaProjectExcessByVesselName(ctx context.Context, vesselName string) ([]EmeaProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, vessel_name, deductible_amount, lien_flag, cancelled_flag
		FROM qnm.emea_project_excess WHERE vessel_name = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExcessByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExcess
	for rows.Next() {
		var r EmeaProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.VesselName, &r.DeductibleAmount, &r.LienFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectExcessByProjectRef returns every emea project excess matching the project ref.
func (s *Store) FindEmeaProjectExcessByProjectRef(ctx context.Context, projectRef string) ([]EmeaProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, vessel_name, deductible_amount, lien_flag, cancelled_flag
		FROM qnm.emea_project_excess WHERE project_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExcessByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExcess
	for rows.Next() {
		var r EmeaProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.VesselName, &r.DeductibleAmount, &r.LienFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

