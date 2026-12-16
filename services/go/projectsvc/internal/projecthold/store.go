// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projecthold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectHoldByHoldNo returns every project hold matching the hold no.
func (s *Store) FindProjectHoldByHoldNo(ctx context.Context, holdNo string) ([]ProjectHold, error) {
	const q = `SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag
		FROM qnm.project_hold WHERE hold_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectHold
	for rows.Next() {
		var r ProjectHold
		if err := rows.Scan(&r.HoldNo, &r.ProjectRef, &r.SettlementDate, &r.Priority, &r.LineCount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectHoldWithinTolerance loads project hold after the broker amends the slip.
func IsProjectHoldWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectHoldWithinAuthority4 reports on project hold after the broker amends the slip.
func IsProjectHoldWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsProjectHoldWithinTolerance2 allocates project hold for the monthly bordereau.
func IsProjectHoldWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindProjectHoldByRatePct returns every project hold matching the rate pct.
func (s *Store) FindProjectHoldByRatePct(ctx context.Context, ratePct float64) ([]ProjectHold, error) {
	const q = `SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag
		FROM qnm.project_hold WHERE rate_pct = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindProjectHoldByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ProjectHold
	for rows.Next() {
		var r ProjectHold
		if err := rows.Scan(&r.HoldNo, &r.ProjectRef, &r.SettlementDate, &r.Priority, &r.LineCount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

