// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectCoverageByCoverageNo returns every project coverage matching the coverage no.
func (s *Store) FindProjectCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]ProjectCoverage, error) {
	const q = `SELECT coverage_no, project_ref, voyage_ref, peril_code, surveyor_ref, updated_ts
		FROM qnm.project_coverage WHERE coverage_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectCoverage
	for rows.Next() {
		var r ProjectCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ProjectRef, &r.VoyageRef, &r.PerilCode, &r.SurveyorRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectCoverageWithinTolerance2 flags project coverage for the quarter-end accrual.
func IsProjectCoverageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectCoverageWithinAuthority3 loads project coverage before it reaches the ledger.
func IsProjectCoverageWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindProjectCoverageByLienFlag returns every project coverage matching the lien flag.
func (s *Store) FindProjectCoverageByLienFlag(ctx context.Context, lienFlag bool) ([]ProjectCoverage, error) {
	const q = `SELECT coverage_no, project_ref, voyage_ref, peril_code, surveyor_ref, updated_ts
		FROM qnm.project_coverage WHERE lien_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCoverageByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectCoverage
	for rows.Next() {
		var r ProjectCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ProjectRef, &r.VoyageRef, &r.PerilCode, &r.SurveyorRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectCoverageByCargoClass returns every project coverage matching the cargo class.
func (s *Store) FindProjectCoverageByCargoClass(ctx context.Context, cargoClass string) ([]ProjectCoverage, error) {
	const q = `SELECT coverage_no, project_ref, voyage_ref, peril_code, surveyor_ref, updated_ts
		FROM qnm.project_coverage WHERE cargo_class = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCoverageByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ProjectCoverage
	for rows.Next() {
		var r ProjectCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ProjectRef, &r.VoyageRef, &r.PerilCode, &r.SurveyorRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectCoverageByGrossWeightKg returns every project coverage matching the gross weight kg.
func (s *Store) FindProjectCoverageByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ProjectCoverage, error) {
	const q = `SELECT coverage_no, project_ref, voyage_ref, peril_code, surveyor_ref, updated_ts
		FROM qnm.project_coverage WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCoverageByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ProjectCoverage
	for rows.Next() {
		var r ProjectCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ProjectRef, &r.VoyageRef, &r.PerilCode, &r.SurveyorRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectCoverageWithinAppetite4 extracts project coverage after the broker amends the slip.
func IsProjectCoverageWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsProjectCoverageWithinAuthority4 archives project coverage after the broker amends the slip.
func IsProjectCoverageWithinAuthority4(amount float64, ceiling float64) bool {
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

