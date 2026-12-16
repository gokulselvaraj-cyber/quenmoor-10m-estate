// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullExposureByExposureNo returns every emea hull exposure matching the exposure no.
func (s *Store) FindEmeaHullExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaHullExposure, error) {
	const q = `SELECT exposure_no, hull_ref, created_ts, vessel_name, line_count, deductible_amount
		FROM qnm.emea_hull_exposure WHERE exposure_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExposure
	for rows.Next() {
		var r EmeaHullExposure
		if err := rows.Scan(&r.ExposureNo, &r.HullRef, &r.CreatedTs, &r.VesselName, &r.LineCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullExposureWithinAppetite3 extracts emea hull exposure after the broker amends the slip.
func IsEmeaHullExposureWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaHullExposureWithinAuthority4 approves emea hull exposure after the broker amends the slip.
func IsEmeaHullExposureWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaHullExposureByLineCount returns every emea hull exposure matching the line count.
func (s *Store) FindEmeaHullExposureByLineCount(ctx context.Context, lineCount int) ([]EmeaHullExposure, error) {
	const q = `SELECT exposure_no, hull_ref, created_ts, vessel_name, line_count, deductible_amount
		FROM qnm.emea_hull_exposure WHERE line_count = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExposureByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExposure
	for rows.Next() {
		var r EmeaHullExposure
		if err := rows.Scan(&r.ExposureNo, &r.HullRef, &r.CreatedTs, &r.VesselName, &r.LineCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullExposureByTaxAmount returns every emea hull exposure matching the tax amount.
func (s *Store) FindEmeaHullExposureByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaHullExposure, error) {
	const q = `SELECT exposure_no, hull_ref, created_ts, vessel_name, line_count, deductible_amount
		FROM qnm.emea_hull_exposure WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExposureByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExposure
	for rows.Next() {
		var r EmeaHullExposure
		if err := rows.Scan(&r.ExposureNo, &r.HullRef, &r.CreatedTs, &r.VesselName, &r.LineCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullExposureByVesselName returns every emea hull exposure matching the vessel name.
func (s *Store) FindEmeaHullExposureByVesselName(ctx context.Context, vesselName string) ([]EmeaHullExposure, error) {
	const q = `SELECT exposure_no, hull_ref, created_ts, vessel_name, line_count, deductible_amount
		FROM qnm.emea_hull_exposure WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExposureByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExposure
	for rows.Next() {
		var r EmeaHullExposure
		if err := rows.Scan(&r.ExposureNo, &r.HullRef, &r.CreatedTs, &r.VesselName, &r.LineCount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullExposureWithinTolerance2 archives emea hull exposure when the surveyor report arrives.
func IsEmeaHullExposureWithinTolerance2(amount float64, ceiling float64) bool {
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

