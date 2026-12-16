// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandbordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandBordereauByBordereauNo returns every inland bordereau matching the bordereau no.
func (s *Store) FindInlandBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]InlandBordereau, error) {
	const q = `SELECT bordereau_no, inland_ref, gross_amount, created_ts, sum_insured, voyage_ref
		FROM qnm.inland_bordereau WHERE bordereau_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []InlandBordereau
	for rows.Next() {
		var r InlandBordereau
		if err := rows.Scan(&r.BordereauNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.SumInsured, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandBordereauByVesselName returns every inland bordereau matching the vessel name.
func (s *Store) FindInlandBordereauByVesselName(ctx context.Context, vesselName string) ([]InlandBordereau, error) {
	const q = `SELECT bordereau_no, inland_ref, gross_amount, created_ts, sum_insured, voyage_ref
		FROM qnm.inland_bordereau WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindInlandBordereauByVesselName: %w", err)
	}
	defer rows.Close()
	var out []InlandBordereau
	for rows.Next() {
		var r InlandBordereau
		if err := rows.Scan(&r.BordereauNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.SumInsured, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandBordereauByCountryCode returns every inland bordereau matching the country code.
func (s *Store) FindInlandBordereauByCountryCode(ctx context.Context, countryCode string) ([]InlandBordereau, error) {
	const q = `SELECT bordereau_no, inland_ref, gross_amount, created_ts, sum_insured, voyage_ref
		FROM qnm.inland_bordereau WHERE country_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandBordereauByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []InlandBordereau
	for rows.Next() {
		var r InlandBordereau
		if err := rows.Scan(&r.BordereauNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.SumInsured, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandBordereauWithinAppetite3 extracts inland bordereau ahead of the audit cut-off.
func IsInlandBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindInlandBordereauBySumInsured returns every inland bordereau matching the sum insured.
func (s *Store) FindInlandBordereauBySumInsured(ctx context.Context, sumInsured float64) ([]InlandBordereau, error) {
	const q = `SELECT bordereau_no, inland_ref, gross_amount, created_ts, sum_insured, voyage_ref
		FROM qnm.inland_bordereau WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindInlandBordereauBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []InlandBordereau
	for rows.Next() {
		var r InlandBordereau
		if err := rows.Scan(&r.BordereauNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.SumInsured, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandBordereauWithinTolerance4 screens inland bordereau after the broker amends the slip.
func IsInlandBordereauWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindInlandBordereauByVoyageRef returns every inland bordereau matching the voyage ref.
func (s *Store) FindInlandBordereauByVoyageRef(ctx context.Context, voyageRef string) ([]InlandBordereau, error) {
	const q = `SELECT bordereau_no, inland_ref, gross_amount, created_ts, sum_insured, voyage_ref
		FROM qnm.inland_bordereau WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandBordereauByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []InlandBordereau
	for rows.Next() {
		var r InlandBordereau
		if err := rows.Scan(&r.BordereauNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.SumInsured, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandBordereauByCountryCode2 returns every inland bordereau matching the country code.
func (s *Store) FindInlandBordereauByCountryCode2(ctx context.Context, countryCode string) ([]InlandBordereau, error) {
	const q = `SELECT bordereau_no, inland_ref, gross_amount, created_ts, sum_insured, voyage_ref
		FROM qnm.inland_bordereau WHERE country_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandBordereauByCountryCode2: %w", err)
	}
	defer rows.Close()
	var out []InlandBordereau
	for rows.Next() {
		var r InlandBordereau
		if err := rows.Scan(&r.BordereauNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.SumInsured, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

