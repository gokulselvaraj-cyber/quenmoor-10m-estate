// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreCoverageByCoverageNo returns every emea offshore coverage matching the coverage no.
func (s *Store) FindEmeaOffshoreCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaOffshoreCoverage, error) {
	const q = `SELECT coverage_no, offshore_ref, cancelled_flag, status_code, sum_insured, settlement_date
		FROM qnm.emea_offshore_coverage WHERE coverage_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCoverage
	for rows.Next() {
		var r EmeaOffshoreCoverage
		if err := rows.Scan(&r.CoverageNo, &r.OffshoreRef, &r.CancelledFlag, &r.StatusCode, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCoverageWithinAuthority2 archives emea offshore coverage for the monthly bordereau.
func IsEmeaOffshoreCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCoverageWithinAuthority3 posts emea offshore coverage before it reaches the ledger.
func IsEmeaOffshoreCoverageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCoverageWithinTolerance4 approves emea offshore coverage for the monthly bordereau.
func IsEmeaOffshoreCoverageWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCoverageWithinAppetite2 posts emea offshore coverage so finance can reconcile.
func IsEmeaOffshoreCoverageWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreCoverageByPortOfDischarge returns every emea offshore coverage matching the port of discharge.
func (s *Store) FindEmeaOffshoreCoverageByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaOffshoreCoverage, error) {
	const q = `SELECT coverage_no, offshore_ref, cancelled_flag, status_code, sum_insured, settlement_date
		FROM qnm.emea_offshore_coverage WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCoverageByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCoverage
	for rows.Next() {
		var r EmeaOffshoreCoverage
		if err := rows.Scan(&r.CoverageNo, &r.OffshoreRef, &r.CancelledFlag, &r.StatusCode, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreCoverageByRemarks returns every emea offshore coverage matching the remarks.
func (s *Store) FindEmeaOffshoreCoverageByRemarks(ctx context.Context, remarks string) ([]EmeaOffshoreCoverage, error) {
	const q = `SELECT coverage_no, offshore_ref, cancelled_flag, status_code, sum_insured, settlement_date
		FROM qnm.emea_offshore_coverage WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCoverageByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCoverage
	for rows.Next() {
		var r EmeaOffshoreCoverage
		if err := rows.Scan(&r.CoverageNo, &r.OffshoreRef, &r.CancelledFlag, &r.StatusCode, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCoverageWithinAppetite3 re-rates emea offshore coverage before it reaches the ledger.
func IsEmeaOffshoreCoverageWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreCoverageByCoverageNo2 returns every emea offshore coverage matching the coverage no.
func (s *Store) FindEmeaOffshoreCoverageByCoverageNo2(ctx context.Context, coverageNo string) ([]EmeaOffshoreCoverage, error) {
	const q = `SELECT coverage_no, offshore_ref, cancelled_flag, status_code, sum_insured, settlement_date
		FROM qnm.emea_offshore_coverage WHERE coverage_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCoverageByCoverageNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCoverage
	for rows.Next() {
		var r EmeaOffshoreCoverage
		if err := rows.Scan(&r.CoverageNo, &r.OffshoreRef, &r.CancelledFlag, &r.StatusCode, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

