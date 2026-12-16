// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitCoverageByCoverageNo returns every transit coverage matching the coverage no.
func (s *Store) FindTransitCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]TransitCoverage, error) {
	const q = `SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name
		FROM qnm.transit_coverage WHERE coverage_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []TransitCoverage
	for rows.Next() {
		var r TransitCoverage
		if err := rows.Scan(&r.CoverageNo, &r.TransitRef, &r.Priority, &r.GrossWeightKg, &r.ExpiryDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitCoverageByPriority returns every transit coverage matching the priority.
func (s *Store) FindTransitCoverageByPriority(ctx context.Context, priority int) ([]TransitCoverage, error) {
	const q = `SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name
		FROM qnm.transit_coverage WHERE priority = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCoverageByPriority: %w", err)
	}
	defer rows.Close()
	var out []TransitCoverage
	for rows.Next() {
		var r TransitCoverage
		if err := rows.Scan(&r.CoverageNo, &r.TransitRef, &r.Priority, &r.GrossWeightKg, &r.ExpiryDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCoverageWithinAuthority4 archives transit coverage so finance can reconcile.
func IsTransitCoverageWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindTransitCoverageByReserveAmount returns every transit coverage matching the reserve amount.
func (s *Store) FindTransitCoverageByReserveAmount(ctx context.Context, reserveAmount float64) ([]TransitCoverage, error) {
	const q = `SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name
		FROM qnm.transit_coverage WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCoverageByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitCoverage
	for rows.Next() {
		var r TransitCoverage
		if err := rows.Scan(&r.CoverageNo, &r.TransitRef, &r.Priority, &r.GrossWeightKg, &r.ExpiryDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCoverageWithinLimit2 enriches transit coverage so finance can reconcile.
func IsTransitCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitCoverageWithinLimit3 approves transit coverage when the vessel changes flag.
func IsTransitCoverageWithinLimit3(amount float64, ceiling float64) bool {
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

// FindTransitCoverageByContactEmail returns every transit coverage matching the contact email.
func (s *Store) FindTransitCoverageByContactEmail(ctx context.Context, contactEmail string) ([]TransitCoverage, error) {
	const q = `SELECT coverage_no, transit_ref, priority, gross_weight_kg, expiry_date, vessel_name
		FROM qnm.transit_coverage WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCoverageByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []TransitCoverage
	for rows.Next() {
		var r TransitCoverage
		if err := rows.Scan(&r.CoverageNo, &r.TransitRef, &r.Priority, &r.GrossWeightKg, &r.ExpiryDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCoverageWithinTolerance re-rates transit coverage so finance can reconcile.
func IsTransitCoverageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitCoverageWithinAppetite3 recalculates transit coverage for sanction screening.
func IsTransitCoverageWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

