// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectlimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectLimitByLimitNo returns every project limit matching the limit no.
func (s *Store) FindProjectLimitByLimitNo(ctx context.Context, limitNo string) ([]ProjectLimit, error) {
	const q = `SELECT limit_no, project_ref, line_count, priority, cancelled_flag, surveyor_ref
		FROM qnm.project_limit WHERE limit_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectLimit
	for rows.Next() {
		var r ProjectLimit
		if err := rows.Scan(&r.LimitNo, &r.ProjectRef, &r.LineCount, &r.Priority, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectLimitWithinLimit3 approves project limit for sanction screening.
func IsProjectLimitWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectLimitWithinLimit4 reverses project limit after the broker amends the slip.
func IsProjectLimitWithinLimit4(amount float64, ceiling float64) bool {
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

// FindProjectLimitBySurveyorRef returns every project limit matching the surveyor ref.
func (s *Store) FindProjectLimitBySurveyorRef(ctx context.Context, surveyorRef string) ([]ProjectLimit, error) {
	const q = `SELECT limit_no, project_ref, line_count, priority, cancelled_flag, surveyor_ref
		FROM qnm.project_limit WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectLimitBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectLimit
	for rows.Next() {
		var r ProjectLimit
		if err := rows.Scan(&r.LimitNo, &r.ProjectRef, &r.LineCount, &r.Priority, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

