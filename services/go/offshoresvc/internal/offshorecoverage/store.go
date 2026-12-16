// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreCoverageByCoverageNo returns every offshore coverage matching the coverage no.
func (s *Store) FindOffshoreCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]OffshoreCoverage, error) {
	const q = `SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount
		FROM qnm.offshore_coverage WHERE coverage_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCoverage
	for rows.Next() {
		var r OffshoreCoverage
		if err := rows.Scan(&r.CoverageNo, &r.OffshoreRef, &r.UpdatedTs, &r.ContainerCount, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCoverageByLienFlag returns every offshore coverage matching the lien flag.
func (s *Store) FindOffshoreCoverageByLienFlag(ctx context.Context, lienFlag bool) ([]OffshoreCoverage, error) {
	const q = `SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount
		FROM qnm.offshore_coverage WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCoverageByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCoverage
	for rows.Next() {
		var r OffshoreCoverage
		if err := rows.Scan(&r.CoverageNo, &r.OffshoreRef, &r.UpdatedTs, &r.ContainerCount, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCoverageBySumInsured returns every offshore coverage matching the sum insured.
func (s *Store) FindOffshoreCoverageBySumInsured(ctx context.Context, sumInsured float64) ([]OffshoreCoverage, error) {
	const q = `SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount
		FROM qnm.offshore_coverage WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCoverageBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCoverage
	for rows.Next() {
		var r OffshoreCoverage
		if err := rows.Scan(&r.CoverageNo, &r.OffshoreRef, &r.UpdatedTs, &r.ContainerCount, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCoverageBySumInsured2 returns every offshore coverage matching the sum insured.
func (s *Store) FindOffshoreCoverageBySumInsured2(ctx context.Context, sumInsured float64) ([]OffshoreCoverage, error) {
	const q = `SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount
		FROM qnm.offshore_coverage WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCoverageBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCoverage
	for rows.Next() {
		var r OffshoreCoverage
		if err := rows.Scan(&r.CoverageNo, &r.OffshoreRef, &r.UpdatedTs, &r.ContainerCount, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreCoverageWithinTolerance8 reconciles offshore coverage for sanction screening.
func IsOffshoreCoverageWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinAuthority3 validates offshore coverage ahead of the audit cut-off.
func IsOffshoreCoverageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinLimit archives offshore coverage so finance can reconcile.
func IsOffshoreCoverageWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinLimit2 reports on offshore coverage when the vessel changes flag.
func IsOffshoreCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinAppetite3 posts offshore coverage when the surveyor report arrives.
func IsOffshoreCoverageWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindOffshoreCoverageByCoverageNo2 returns every offshore coverage matching the coverage no.
func (s *Store) FindOffshoreCoverageByCoverageNo2(ctx context.Context, coverageNo string) ([]OffshoreCoverage, error) {
	const q = `SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount
		FROM qnm.offshore_coverage WHERE coverage_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCoverageByCoverageNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCoverage
	for rows.Next() {
		var r OffshoreCoverage
		if err := rows.Scan(&r.CoverageNo, &r.OffshoreRef, &r.UpdatedTs, &r.ContainerCount, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

