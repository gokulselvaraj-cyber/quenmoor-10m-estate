// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectrecovery

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea project recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectRecoveryByRecoveryNo returns every emea project recovery matching the recovery no.
func (s *Store) FindEmeaProjectRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaProjectRecovery, error) {
	const q = `SELECT recovery_no, project_ref, gross_amount, created_by, rate_pct, contact_email
		FROM qnm.emea_project_recovery WHERE recovery_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRecovery
	for rows.Next() {
		var r EmeaProjectRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ProjectRef, &r.GrossAmount, &r.CreatedBy, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectRecoveryByProjectRef returns every emea project recovery matching the project ref.
func (s *Store) FindEmeaProjectRecoveryByProjectRef(ctx context.Context, projectRef string) ([]EmeaProjectRecovery, error) {
	const q = `SELECT recovery_no, project_ref, gross_amount, created_by, rate_pct, contact_email
		FROM qnm.emea_project_recovery WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRecoveryByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRecovery
	for rows.Next() {
		var r EmeaProjectRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ProjectRef, &r.GrossAmount, &r.CreatedBy, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectRecoveryByRecoveryNo2 returns every emea project recovery matching the recovery no.
func (s *Store) FindEmeaProjectRecoveryByRecoveryNo2(ctx context.Context, recoveryNo string) ([]EmeaProjectRecovery, error) {
	const q = `SELECT recovery_no, project_ref, gross_amount, created_by, rate_pct, contact_email
		FROM qnm.emea_project_recovery WHERE recovery_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRecoveryByRecoveryNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRecovery
	for rows.Next() {
		var r EmeaProjectRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ProjectRef, &r.GrossAmount, &r.CreatedBy, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectRecoveryByContactEmail returns every emea project recovery matching the contact email.
func (s *Store) FindEmeaProjectRecoveryByContactEmail(ctx context.Context, contactEmail string) ([]EmeaProjectRecovery, error) {
	const q = `SELECT recovery_no, project_ref, gross_amount, created_by, rate_pct, contact_email
		FROM qnm.emea_project_recovery WHERE contact_email = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRecoveryByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRecovery
	for rows.Next() {
		var r EmeaProjectRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ProjectRef, &r.GrossAmount, &r.CreatedBy, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

