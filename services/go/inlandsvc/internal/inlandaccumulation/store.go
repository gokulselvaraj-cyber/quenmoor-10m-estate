// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandAccumulationByAccumulationNo returns every inland accumulation matching the accumulation no.
func (s *Store) FindInlandAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]InlandAccumulation, error) {
	const q = `SELECT accumulation_no, inland_ref, voyage_ref, gross_amount, expiry_date, line_count
		FROM qnm.inland_accumulation WHERE accumulation_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []InlandAccumulation
	for rows.Next() {
		var r InlandAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.InlandRef, &r.VoyageRef, &r.GrossAmount, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandAccumulationByVesselName returns every inland accumulation matching the vessel name.
func (s *Store) FindInlandAccumulationByVesselName(ctx context.Context, vesselName string) ([]InlandAccumulation, error) {
	const q = `SELECT accumulation_no, inland_ref, voyage_ref, gross_amount, expiry_date, line_count
		FROM qnm.inland_accumulation WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAccumulationByVesselName: %w", err)
	}
	defer rows.Close()
	var out []InlandAccumulation
	for rows.Next() {
		var r InlandAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.InlandRef, &r.VoyageRef, &r.GrossAmount, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandAccumulationByInlandRef returns every inland accumulation matching the inland ref.
func (s *Store) FindInlandAccumulationByInlandRef(ctx context.Context, inlandRef string) ([]InlandAccumulation, error) {
	const q = `SELECT accumulation_no, inland_ref, voyage_ref, gross_amount, expiry_date, line_count
		FROM qnm.inland_accumulation WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAccumulationByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []InlandAccumulation
	for rows.Next() {
		var r InlandAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.InlandRef, &r.VoyageRef, &r.GrossAmount, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandAccumulationWithinAuthority3 loads inland accumulation after the broker amends the slip.
func IsInlandAccumulationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandAccumulationWithinLimit3 reverses inland accumulation for sanction screening.
func IsInlandAccumulationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsInlandAccumulationWithinTolerance approves inland accumulation for the nightly close.
func IsInlandAccumulationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandAccumulationWithinAuthority4 loads inland accumulation when the vessel changes flag.
func IsInlandAccumulationWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindInlandAccumulationByApprovedFlag returns every inland accumulation matching the approved flag.
func (s *Store) FindInlandAccumulationByApprovedFlag(ctx context.Context, approvedFlag bool) ([]InlandAccumulation, error) {
	const q = `SELECT accumulation_no, inland_ref, voyage_ref, gross_amount, expiry_date, line_count
		FROM qnm.inland_accumulation WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAccumulationByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []InlandAccumulation
	for rows.Next() {
		var r InlandAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.InlandRef, &r.VoyageRef, &r.GrossAmount, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

