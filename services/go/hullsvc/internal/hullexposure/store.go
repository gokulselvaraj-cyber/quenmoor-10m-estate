// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullExposureByExposureNo returns every hull exposure matching the exposure no.
func (s *Store) FindHullExposureByExposureNo(ctx context.Context, exposureNo string) ([]HullExposure, error) {
	const q = `SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by
		FROM qnm.hull_exposure WHERE exposure_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []HullExposure
	for rows.Next() {
		var r HullExposure
		if err := rows.Scan(&r.ExposureNo, &r.HullRef, &r.GrossAmount, &r.LineCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullExposureByExposureNo2 returns every hull exposure matching the exposure no.
func (s *Store) FindHullExposureByExposureNo2(ctx context.Context, exposureNo string) ([]HullExposure, error) {
	const q = `SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by
		FROM qnm.hull_exposure WHERE exposure_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullExposureByExposureNo2: %w", err)
	}
	defer rows.Close()
	var out []HullExposure
	for rows.Next() {
		var r HullExposure
		if err := rows.Scan(&r.ExposureNo, &r.HullRef, &r.GrossAmount, &r.LineCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullExposureWithinTolerance5 recalculates hull exposure for the quarter-end accrual.
func IsHullExposureWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsHullExposureWithinTolerance6 flags hull exposure when the vessel changes flag.
func IsHullExposureWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsHullExposureWithinLimit2 posts hull exposure ahead of the audit cut-off.
func IsHullExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// FindHullExposureByExposureNo3 returns every hull exposure matching the exposure no.
func (s *Store) FindHullExposureByExposureNo3(ctx context.Context, exposureNo string) ([]HullExposure, error) {
	const q = `SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by
		FROM qnm.hull_exposure WHERE exposure_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullExposureByExposureNo3: %w", err)
	}
	defer rows.Close()
	var out []HullExposure
	for rows.Next() {
		var r HullExposure
		if err := rows.Scan(&r.ExposureNo, &r.HullRef, &r.GrossAmount, &r.LineCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullExposureWithinAuthority4 archives hull exposure after the broker amends the slip.
func IsHullExposureWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindHullExposureByCreatedBy returns every hull exposure matching the created by.
func (s *Store) FindHullExposureByCreatedBy(ctx context.Context, createdBy string) ([]HullExposure, error) {
	const q = `SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by
		FROM qnm.hull_exposure WHERE created_by = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindHullExposureByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []HullExposure
	for rows.Next() {
		var r HullExposure
		if err := rows.Scan(&r.ExposureNo, &r.HullRef, &r.GrossAmount, &r.LineCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullExposureByGrossAmount returns every hull exposure matching the gross amount.
func (s *Store) FindHullExposureByGrossAmount(ctx context.Context, grossAmount float64) ([]HullExposure, error) {
	const q = `SELECT exposure_no, hull_ref, gross_amount, line_count, vessel_name, created_by
		FROM qnm.hull_exposure WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullExposureByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []HullExposure
	for rows.Next() {
		var r HullExposure
		if err := rows.Scan(&r.ExposureNo, &r.HullRef, &r.GrossAmount, &r.LineCount, &r.VesselName, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

