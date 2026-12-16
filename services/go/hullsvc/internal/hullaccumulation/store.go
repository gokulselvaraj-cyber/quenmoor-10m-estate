// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullAccumulationByAccumulationNo returns every hull accumulation matching the accumulation no.
func (s *Store) FindHullAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]HullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref
		FROM qnm.hull_accumulation WHERE accumulation_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []HullAccumulation
	for rows.Next() {
		var r HullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.InsuredName, &r.VesselName, &r.PortOfDischarge, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullAccumulationByVesselName returns every hull accumulation matching the vessel name.
func (s *Store) FindHullAccumulationByVesselName(ctx context.Context, vesselName string) ([]HullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref
		FROM qnm.hull_accumulation WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindHullAccumulationByVesselName: %w", err)
	}
	defer rows.Close()
	var out []HullAccumulation
	for rows.Next() {
		var r HullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.InsuredName, &r.VesselName, &r.PortOfDischarge, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullAccumulationByVesselName2 returns every hull accumulation matching the vessel name.
func (s *Store) FindHullAccumulationByVesselName2(ctx context.Context, vesselName string) ([]HullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref
		FROM qnm.hull_accumulation WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindHullAccumulationByVesselName2: %w", err)
	}
	defer rows.Close()
	var out []HullAccumulation
	for rows.Next() {
		var r HullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.InsuredName, &r.VesselName, &r.PortOfDischarge, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullAccumulationWithinTolerance4 extracts hull accumulation for the quarter-end accrual.
func IsHullAccumulationWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindHullAccumulationByHullRef returns every hull accumulation matching the hull ref.
func (s *Store) FindHullAccumulationByHullRef(ctx context.Context, hullRef string) ([]HullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref
		FROM qnm.hull_accumulation WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullAccumulationByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullAccumulation
	for rows.Next() {
		var r HullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.InsuredName, &r.VesselName, &r.PortOfDischarge, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullAccumulationByInsuredName returns every hull accumulation matching the insured name.
func (s *Store) FindHullAccumulationByInsuredName(ctx context.Context, insuredName string) ([]HullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref
		FROM qnm.hull_accumulation WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindHullAccumulationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []HullAccumulation
	for rows.Next() {
		var r HullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.InsuredName, &r.VesselName, &r.PortOfDischarge, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullAccumulationByRemarks returns every hull accumulation matching the remarks.
func (s *Store) FindHullAccumulationByRemarks(ctx context.Context, remarks string) ([]HullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref
		FROM qnm.hull_accumulation WHERE remarks = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindHullAccumulationByRemarks: %w", err)
	}
	defer rows.Close()
	var out []HullAccumulation
	for rows.Next() {
		var r HullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.InsuredName, &r.VesselName, &r.PortOfDischarge, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullAccumulationByPortOfDischarge returns every hull accumulation matching the port of discharge.
func (s *Store) FindHullAccumulationByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]HullAccumulation, error) {
	const q = `SELECT accumulation_no, hull_ref, insured_name, vessel_name, port_of_discharge, voyage_ref
		FROM qnm.hull_accumulation WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindHullAccumulationByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []HullAccumulation
	for rows.Next() {
		var r HullAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.HullRef, &r.InsuredName, &r.VesselName, &r.PortOfDischarge, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

