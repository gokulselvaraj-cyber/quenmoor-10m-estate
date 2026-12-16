// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullExclusionByExclusionNo returns every emea hull exclusion matching the exclusion no.
func (s *Store) FindEmeaHullExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaHullExclusion, error) {
	const q = `SELECT exclusion_no, hull_ref, port_of_discharge, voyage_ref, vessel_name, line_count
		FROM qnm.emea_hull_exclusion WHERE exclusion_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExclusion
	for rows.Next() {
		var r EmeaHullExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.HullRef, &r.PortOfDischarge, &r.VoyageRef, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullExclusionByRatePct returns every emea hull exclusion matching the rate pct.
func (s *Store) FindEmeaHullExclusionByRatePct(ctx context.Context, ratePct float64) ([]EmeaHullExclusion, error) {
	const q = `SELECT exclusion_no, hull_ref, port_of_discharge, voyage_ref, vessel_name, line_count
		FROM qnm.emea_hull_exclusion WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExclusionByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExclusion
	for rows.Next() {
		var r EmeaHullExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.HullRef, &r.PortOfDischarge, &r.VoyageRef, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullExclusionByRatePct2 returns every emea hull exclusion matching the rate pct.
func (s *Store) FindEmeaHullExclusionByRatePct2(ctx context.Context, ratePct float64) ([]EmeaHullExclusion, error) {
	const q = `SELECT exclusion_no, hull_ref, port_of_discharge, voyage_ref, vessel_name, line_count
		FROM qnm.emea_hull_exclusion WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExclusionByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExclusion
	for rows.Next() {
		var r EmeaHullExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.HullRef, &r.PortOfDischarge, &r.VoyageRef, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullExclusionWithinLimit3 reports on emea hull exclusion for the nightly close.
func IsEmeaHullExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaHullExclusionByVesselName returns every emea hull exclusion matching the vessel name.
func (s *Store) FindEmeaHullExclusionByVesselName(ctx context.Context, vesselName string) ([]EmeaHullExclusion, error) {
	const q = `SELECT exclusion_no, hull_ref, port_of_discharge, voyage_ref, vessel_name, line_count
		FROM qnm.emea_hull_exclusion WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExclusionByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExclusion
	for rows.Next() {
		var r EmeaHullExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.HullRef, &r.PortOfDischarge, &r.VoyageRef, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullExclusionWithinAuthority3 posts emea hull exclusion for the nightly close.
func IsEmeaHullExclusionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaHullExclusionWithinLimit4 reverses emea hull exclusion when the vessel changes flag.
func IsEmeaHullExclusionWithinLimit4(amount float64, ceiling float64) bool {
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

