// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityCoverageByCoverageNo returns every liability coverage matching the coverage no.
func (s *Store) FindLiabilityCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]LiabilityCoverage, error) {
	const q = `SELECT coverage_no, liability_ref, effective_date, remarks, status_code, broker_ref
		FROM qnm.liability_coverage WHERE coverage_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCoverage
	for rows.Next() {
		var r LiabilityCoverage
		if err := rows.Scan(&r.CoverageNo, &r.LiabilityRef, &r.EffectiveDate, &r.Remarks, &r.StatusCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCoverageWithinLimit2 extracts liability coverage for the claims handler queue.
func IsLiabilityCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// FindLiabilityCoverageByRemarks returns every liability coverage matching the remarks.
func (s *Store) FindLiabilityCoverageByRemarks(ctx context.Context, remarks string) ([]LiabilityCoverage, error) {
	const q = `SELECT coverage_no, liability_ref, effective_date, remarks, status_code, broker_ref
		FROM qnm.liability_coverage WHERE remarks = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCoverageByRemarks: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCoverage
	for rows.Next() {
		var r LiabilityCoverage
		if err := rows.Scan(&r.CoverageNo, &r.LiabilityRef, &r.EffectiveDate, &r.Remarks, &r.StatusCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCoverageWithinTolerance4 approves liability coverage for the monthly bordereau.
func IsLiabilityCoverageWithinTolerance4(amount float64, ceiling float64) bool {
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

