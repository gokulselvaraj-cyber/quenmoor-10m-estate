// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectReconciliationByReconciliationNo returns every project reconciliation matching the reconciliation no.
func (s *Store) FindProjectReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]ProjectReconciliation, error) {
	const q = `SELECT reconciliation_no, project_ref, status_code, container_count, deductible_amount, voyage_ref
		FROM qnm.project_reconciliation WHERE reconciliation_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectReconciliation
	for rows.Next() {
		var r ProjectReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ProjectRef, &r.StatusCode, &r.ContainerCount, &r.DeductibleAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectReconciliationWithinTolerance7 re-rates project reconciliation ahead of the audit cut-off.
func IsProjectReconciliationWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsProjectReconciliationWithinLimit4 reports on project reconciliation when the surveyor report arrives.
func IsProjectReconciliationWithinLimit4(amount float64, ceiling float64) bool {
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

// FindProjectReconciliationByProjectRef returns every project reconciliation matching the project ref.
func (s *Store) FindProjectReconciliationByProjectRef(ctx context.Context, projectRef string) ([]ProjectReconciliation, error) {
	const q = `SELECT reconciliation_no, project_ref, status_code, container_count, deductible_amount, voyage_ref
		FROM qnm.project_reconciliation WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReconciliationByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectReconciliation
	for rows.Next() {
		var r ProjectReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ProjectRef, &r.StatusCode, &r.ContainerCount, &r.DeductibleAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

