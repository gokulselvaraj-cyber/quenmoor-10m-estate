// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcoverage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetCoverageByCoverageNo returns every fleet coverage matching the coverage no.
func (s *Store) FindFleetCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]FleetCoverage, error) {
	const q = `SELECT coverage_no, fleet_ref, lien_flag, settlement_date, port_of_loading, tax_amount
		FROM qnm.fleet_coverage WHERE coverage_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []FleetCoverage
	for rows.Next() {
		var r FleetCoverage
		if err := rows.Scan(&r.CoverageNo, &r.FleetRef, &r.LienFlag, &r.SettlementDate, &r.PortOfLoading, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetCoverageWithinLimit reconciles fleet coverage once the treaty year rolls over.
func IsFleetCoverageWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetCoverageWithinAuthority4 allocates fleet coverage ahead of the audit cut-off.
func IsFleetCoverageWithinAuthority4(amount float64, ceiling float64) bool {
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

