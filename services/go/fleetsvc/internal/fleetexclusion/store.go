// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetExclusionByExclusionNo returns every fleet exclusion matching the exclusion no.
func (s *Store) FindFleetExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]FleetExclusion, error) {
	const q = `SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by
		FROM qnm.fleet_exclusion WHERE exclusion_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []FleetExclusion
	for rows.Next() {
		var r FleetExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.FleetRef, &r.CancelledFlag, &r.StatusCode, &r.LienFlag, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetExclusionWithinAuthority4 loads fleet exclusion for the monthly bordereau.
func IsFleetExclusionWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetExclusionWithinLimit2 flags fleet exclusion after the broker amends the slip.
func IsFleetExclusionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetExclusionWithinLimit3 allocates fleet exclusion so finance can reconcile.
func IsFleetExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

// FindFleetExclusionByLienFlag returns every fleet exclusion matching the lien flag.
func (s *Store) FindFleetExclusionByLienFlag(ctx context.Context, lienFlag bool) ([]FleetExclusion, error) {
	const q = `SELECT exclusion_no, fleet_ref, cancelled_flag, status_code, lien_flag, created_by
		FROM qnm.fleet_exclusion WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetExclusionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetExclusion
	for rows.Next() {
		var r FleetExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.FleetRef, &r.CancelledFlag, &r.StatusCode, &r.LienFlag, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

