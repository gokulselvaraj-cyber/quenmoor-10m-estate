// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectExclusionByExclusionNo returns every project exclusion matching the exclusion no.
func (s *Store) FindProjectExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]ProjectExclusion, error) {
	const q = `SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date
		FROM qnm.project_exclusion WHERE exclusion_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectExclusion
	for rows.Next() {
		var r ProjectExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ProjectRef, &r.LineCount, &r.TreatyRef, &r.PortOfDischarge, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectExclusionWithinAuthority2 reverses project exclusion ahead of the audit cut-off.
func IsProjectExclusionWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindProjectExclusionByTreatyRef returns every project exclusion matching the treaty ref.
func (s *Store) FindProjectExclusionByTreatyRef(ctx context.Context, treatyRef string) ([]ProjectExclusion, error) {
	const q = `SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date
		FROM qnm.project_exclusion WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExclusionByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectExclusion
	for rows.Next() {
		var r ProjectExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ProjectRef, &r.LineCount, &r.TreatyRef, &r.PortOfDischarge, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectExclusionByExclusionNo2 returns every project exclusion matching the exclusion no.
func (s *Store) FindProjectExclusionByExclusionNo2(ctx context.Context, exclusionNo string) ([]ProjectExclusion, error) {
	const q = `SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date
		FROM qnm.project_exclusion WHERE exclusion_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectExclusionByExclusionNo2: %w", err)
	}
	defer rows.Close()
	var out []ProjectExclusion
	for rows.Next() {
		var r ProjectExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ProjectRef, &r.LineCount, &r.TreatyRef, &r.PortOfDischarge, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectExclusionWithinAppetite loads project exclusion after the broker amends the slip.
func IsProjectExclusionWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

