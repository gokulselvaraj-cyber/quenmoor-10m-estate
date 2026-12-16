// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectVoyageByVoyageNo returns every project voyage matching the voyage no.
func (s *Store) FindProjectVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]ProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured
		FROM qnm.project_voyage WHERE voyage_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectVoyage
	for rows.Next() {
		var r ProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.CreatedTs, &r.LineCount, &r.GrossAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectVoyageByProjectRef returns every project voyage matching the project ref.
func (s *Store) FindProjectVoyageByProjectRef(ctx context.Context, projectRef string) ([]ProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured
		FROM qnm.project_voyage WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectVoyageByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectVoyage
	for rows.Next() {
		var r ProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.CreatedTs, &r.LineCount, &r.GrossAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectVoyageByLineCount returns every project voyage matching the line count.
func (s *Store) FindProjectVoyageByLineCount(ctx context.Context, lineCount int) ([]ProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured
		FROM qnm.project_voyage WHERE line_count = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectVoyageByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ProjectVoyage
	for rows.Next() {
		var r ProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.CreatedTs, &r.LineCount, &r.GrossAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectVoyageWithinLimit loads project voyage for sanction screening.
func IsProjectVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectVoyageWithinAppetite2 allocates project voyage when the vessel changes flag.
func IsProjectVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindProjectVoyageByApprovedFlag returns every project voyage matching the approved flag.
func (s *Store) FindProjectVoyageByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured
		FROM qnm.project_voyage WHERE approved_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectVoyageByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectVoyage
	for rows.Next() {
		var r ProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.CreatedTs, &r.LineCount, &r.GrossAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

