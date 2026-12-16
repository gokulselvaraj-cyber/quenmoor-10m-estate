// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandVesselByVesselNo returns every emea inland vessel matching the vessel no.
func (s *Store) FindEmeaInlandVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaInlandVessel, error) {
	const q = `SELECT vessel_no, inland_ref, deductible_amount, voyage_ref, insured_name, tax_amount
		FROM qnm.emea_inland_vessel WHERE vessel_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandVessel
	for rows.Next() {
		var r EmeaInlandVessel
		if err := rows.Scan(&r.VesselNo, &r.InlandRef, &r.DeductibleAmount, &r.VoyageRef, &r.InsuredName, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandVesselWithinAppetite3 reverses emea inland vessel for sanction screening.
func IsEmeaInlandVesselWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandVesselByVoyageRef returns every emea inland vessel matching the voyage ref.
func (s *Store) FindEmeaInlandVesselByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaInlandVessel, error) {
	const q = `SELECT vessel_no, inland_ref, deductible_amount, voyage_ref, insured_name, tax_amount
		FROM qnm.emea_inland_vessel WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandVesselByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandVessel
	for rows.Next() {
		var r EmeaInlandVessel
		if err := rows.Scan(&r.VesselNo, &r.InlandRef, &r.DeductibleAmount, &r.VoyageRef, &r.InsuredName, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandVesselWithinTolerance2 reports on emea inland vessel when the surveyor report arrives.
func IsEmeaInlandVesselWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaInlandVesselByUpdatedTs returns every emea inland vessel matching the updated ts.
func (s *Store) FindEmeaInlandVesselByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaInlandVessel, error) {
	const q = `SELECT vessel_no, inland_ref, deductible_amount, voyage_ref, insured_name, tax_amount
		FROM qnm.emea_inland_vessel WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandVesselByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandVessel
	for rows.Next() {
		var r EmeaInlandVessel
		if err := rows.Scan(&r.VesselNo, &r.InlandRef, &r.DeductibleAmount, &r.VoyageRef, &r.InsuredName, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

