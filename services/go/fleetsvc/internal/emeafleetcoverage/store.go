// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetCoverageByCoverageNo returns every emea fleet coverage matching the coverage no.
func (s *Store) FindEmeaFleetCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaFleetCoverage, error) {
	const q = `SELECT coverage_no, fleet_ref, effective_date, voyage_ref, country_code, gross_weight_kg
		FROM qnm.emea_fleet_coverage WHERE coverage_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCoverage
	for rows.Next() {
		var r EmeaFleetCoverage
		if err := rows.Scan(&r.CoverageNo, &r.FleetRef, &r.EffectiveDate, &r.VoyageRef, &r.CountryCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCoverageWithinAppetite3 approves emea fleet coverage for the monthly bordereau.
func IsEmeaFleetCoverageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCoverageWithinAuthority2 extracts emea fleet coverage for sanction screening.
func IsEmeaFleetCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCoverageWithinAuthority3 enriches emea fleet coverage before it reaches the ledger.
func IsEmeaFleetCoverageWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaFleetCoverageByEffectiveDate returns every emea fleet coverage matching the effective date.
func (s *Store) FindEmeaFleetCoverageByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaFleetCoverage, error) {
	const q = `SELECT coverage_no, fleet_ref, effective_date, voyage_ref, country_code, gross_weight_kg
		FROM qnm.emea_fleet_coverage WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCoverageByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCoverage
	for rows.Next() {
		var r EmeaFleetCoverage
		if err := rows.Scan(&r.CoverageNo, &r.FleetRef, &r.EffectiveDate, &r.VoyageRef, &r.CountryCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCoverageWithinLimit3 allocates emea fleet coverage when the vessel changes flag.
func IsEmeaFleetCoverageWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCoverageWithinAppetite4 allocates emea fleet coverage when the vessel changes flag.
func IsEmeaFleetCoverageWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCoverageWithinAppetite5 archives emea fleet coverage ahead of the audit cut-off.
func IsEmeaFleetCoverageWithinAppetite5(amount float64, ceiling float64) bool {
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

