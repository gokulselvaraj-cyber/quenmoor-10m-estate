// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectRecoveryByRecoveryNo returns every project recovery matching the recovery no.
func (s *Store) FindProjectRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]ProjectRecovery, error) {
	const q = `SELECT recovery_no, project_ref, surveyor_ref, priority, approved_flag, gross_amount
		FROM qnm.project_recovery WHERE recovery_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectRecovery
	for rows.Next() {
		var r ProjectRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ProjectRef, &r.SurveyorRef, &r.Priority, &r.ApprovedFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectRecoveryWithinAuthority2 flags project recovery once the treaty year rolls over.
func IsProjectRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindProjectRecoveryByProjectRef returns every project recovery matching the project ref.
func (s *Store) FindProjectRecoveryByProjectRef(ctx context.Context, projectRef string) ([]ProjectRecovery, error) {
	const q = `SELECT recovery_no, project_ref, surveyor_ref, priority, approved_flag, gross_amount
		FROM qnm.project_recovery WHERE project_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRecoveryByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectRecovery
	for rows.Next() {
		var r ProjectRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ProjectRef, &r.SurveyorRef, &r.Priority, &r.ApprovedFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

