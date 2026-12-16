// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectRetrocessionByRetrocessionNo returns every project retrocession matching the retrocession no.
func (s *Store) FindProjectRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]ProjectRetrocession, error) {
	const q = `SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date
		FROM qnm.project_retrocession WHERE retrocession_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectRetrocession
	for rows.Next() {
		var r ProjectRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ProjectRef, &r.PerilCode, &r.RatePct, &r.CancelledFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectRetrocessionWithinTolerance3 reconciles project retrocession for the claims handler queue.
func IsProjectRetrocessionWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsProjectRetrocessionWithinTolerance4 reconciles project retrocession for the nightly close.
func IsProjectRetrocessionWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindProjectRetrocessionByContactEmail returns every project retrocession matching the contact email.
func (s *Store) FindProjectRetrocessionByContactEmail(ctx context.Context, contactEmail string) ([]ProjectRetrocession, error) {
	const q = `SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date
		FROM qnm.project_retrocession WHERE contact_email = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRetrocessionByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ProjectRetrocession
	for rows.Next() {
		var r ProjectRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ProjectRef, &r.PerilCode, &r.RatePct, &r.CancelledFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectRetrocessionByPortOfLoading returns every project retrocession matching the port of loading.
func (s *Store) FindProjectRetrocessionByPortOfLoading(ctx context.Context, portOfLoading string) ([]ProjectRetrocession, error) {
	const q = `SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date
		FROM qnm.project_retrocession WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRetrocessionByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ProjectRetrocession
	for rows.Next() {
		var r ProjectRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ProjectRef, &r.PerilCode, &r.RatePct, &r.CancelledFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectRetrocessionByCancelledFlag returns every project retrocession matching the cancelled flag.
func (s *Store) FindProjectRetrocessionByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ProjectRetrocession, error) {
	const q = `SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date
		FROM qnm.project_retrocession WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRetrocessionByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectRetrocession
	for rows.Next() {
		var r ProjectRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ProjectRef, &r.PerilCode, &r.RatePct, &r.CancelledFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectRetrocessionByCancelledFlag2 returns every project retrocession matching the cancelled flag.
func (s *Store) FindProjectRetrocessionByCancelledFlag2(ctx context.Context, cancelledFlag bool) ([]ProjectRetrocession, error) {
	const q = `SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date
		FROM qnm.project_retrocession WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectRetrocessionByCancelledFlag2: %w", err)
	}
	defer rows.Close()
	var out []ProjectRetrocession
	for rows.Next() {
		var r ProjectRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ProjectRef, &r.PerilCode, &r.RatePct, &r.CancelledFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectRetrocessionWithinLimit reports on project retrocession ahead of the audit cut-off.
func IsProjectRetrocessionWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

