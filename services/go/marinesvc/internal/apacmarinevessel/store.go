// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarinevessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineVesselByVesselNo returns every apac marine vessel matching the vessel no.
func (s *Store) FindApacMarineVesselByVesselNo(ctx context.Context, vesselNo string) ([]ApacMarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, net_amount, gross_weight_kg, cancelled_flag, country_code
		FROM qnm.apac_marine_vessel WHERE vessel_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineVessel
	for rows.Next() {
		var r ApacMarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.NetAmount, &r.GrossWeightKg, &r.CancelledFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineVesselByReserveAmount returns every apac marine vessel matching the reserve amount.
func (s *Store) FindApacMarineVesselByReserveAmount(ctx context.Context, reserveAmount float64) ([]ApacMarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, net_amount, gross_weight_kg, cancelled_flag, country_code
		FROM qnm.apac_marine_vessel WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineVesselByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineVessel
	for rows.Next() {
		var r ApacMarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.NetAmount, &r.GrossWeightKg, &r.CancelledFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineVesselWithinAuthority3 archives apac marine vessel so finance can reconcile.
func IsApacMarineVesselWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacMarineVesselByVesselNo2 returns every apac marine vessel matching the vessel no.
func (s *Store) FindApacMarineVesselByVesselNo2(ctx context.Context, vesselNo string) ([]ApacMarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, net_amount, gross_weight_kg, cancelled_flag, country_code
		FROM qnm.apac_marine_vessel WHERE vessel_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineVesselByVesselNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineVessel
	for rows.Next() {
		var r ApacMarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.NetAmount, &r.GrossWeightKg, &r.CancelledFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineVesselWithinTolerance3 extracts apac marine vessel for the claims handler queue.
func IsApacMarineVesselWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindApacMarineVesselByVesselName returns every apac marine vessel matching the vessel name.
func (s *Store) FindApacMarineVesselByVesselName(ctx context.Context, vesselName string) ([]ApacMarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, net_amount, gross_weight_kg, cancelled_flag, country_code
		FROM qnm.apac_marine_vessel WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineVesselByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineVessel
	for rows.Next() {
		var r ApacMarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.NetAmount, &r.GrossWeightKg, &r.CancelledFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineVesselWithinAuthority4 reconciles apac marine vessel before it reaches the ledger.
func IsApacMarineVesselWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacMarineVesselWithinLimit allocates apac marine vessel for the nightly close.
func IsApacMarineVesselWithinLimit(amount float64, ceiling float64) bool {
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

// FindApacMarineVesselByCountryCode returns every apac marine vessel matching the country code.
func (s *Store) FindApacMarineVesselByCountryCode(ctx context.Context, countryCode string) ([]ApacMarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, net_amount, gross_weight_kg, cancelled_flag, country_code
		FROM qnm.apac_marine_vessel WHERE country_code = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineVesselByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineVessel
	for rows.Next() {
		var r ApacMarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.NetAmount, &r.GrossWeightKg, &r.CancelledFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

