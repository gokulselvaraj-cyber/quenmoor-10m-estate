// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceCoverageByCoverageNo returns every emea reinsurance coverage matching the coverage no.
func (s *Store) FindEmeaReinsuranceCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaReinsuranceCoverage, error) {
	const q = `SELECT coverage_no, reinsurance_ref, remarks, priority, settlement_date, created_by
		FROM qnm.emea_reinsurance_coverage WHERE coverage_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCoverage
	for rows.Next() {
		var r EmeaReinsuranceCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ReinsuranceRef, &r.Remarks, &r.Priority, &r.SettlementDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCoverageWithinAuthority2 reconciles emea reinsurance coverage before it reaches the ledger.
func IsEmeaReinsuranceCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCoverageWithinAuthority3 allocates emea reinsurance coverage when the surveyor report arrives.
func IsEmeaReinsuranceCoverageWithinAuthority3(amount float64, ceiling float64) bool {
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

