// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectExcessByExcessNo returns every project excess matching the excess no.
func (s *Store) FindProjectExcessByExcessNo(ctx context.Context, excessNo string) ([]ProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, rate_pct, approved_flag, container_count, reserve_amount
		FROM qnm.project_excess WHERE excess_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectExcess
	for rows.Next() {
		var r ProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.RatePct, &r.ApprovedFlag, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectExcessByExcessNo2 returns every project excess matching the excess no.
func (s *Store) FindProjectExcessByExcessNo2(ctx context.Context, excessNo string) ([]ProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, rate_pct, approved_flag, container_count, reserve_amount
		FROM qnm.project_excess WHERE excess_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExcessByExcessNo2: %w", err)
	}
	defer rows.Close()
	var out []ProjectExcess
	for rows.Next() {
		var r ProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.RatePct, &r.ApprovedFlag, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectExcessByApprovedFlag returns every project excess matching the approved flag.
func (s *Store) FindProjectExcessByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, rate_pct, approved_flag, container_count, reserve_amount
		FROM qnm.project_excess WHERE approved_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExcessByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectExcess
	for rows.Next() {
		var r ProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.RatePct, &r.ApprovedFlag, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectExcessWithinTolerance2 allocates project excess when the vessel changes flag.
func IsProjectExcessWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectExcessWithinLimit approves project excess once the treaty year rolls over.
func IsProjectExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectExcessWithinAppetite reconciles project excess for the quarter-end accrual.
func IsProjectExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// FindProjectExcessByRatePct returns every project excess matching the rate pct.
func (s *Store) FindProjectExcessByRatePct(ctx context.Context, ratePct float64) ([]ProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, rate_pct, approved_flag, container_count, reserve_amount
		FROM qnm.project_excess WHERE rate_pct = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExcessByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ProjectExcess
	for rows.Next() {
		var r ProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.RatePct, &r.ApprovedFlag, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectExcessWithinAuthority6 reconciles project excess for the nightly close.
func IsProjectExcessWithinAuthority6(amount float64, ceiling float64) bool {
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

// FindProjectExcessByContactEmail returns every project excess matching the contact email.
func (s *Store) FindProjectExcessByContactEmail(ctx context.Context, contactEmail string) ([]ProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, rate_pct, approved_flag, container_count, reserve_amount
		FROM qnm.project_excess WHERE contact_email = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExcessByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ProjectExcess
	for rows.Next() {
		var r ProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.RatePct, &r.ApprovedFlag, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

