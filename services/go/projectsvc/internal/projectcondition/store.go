// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectConditionByConditionNo returns every project condition matching the condition no.
func (s *Store) FindProjectConditionByConditionNo(ctx context.Context, conditionNo string) ([]ProjectCondition, error) {
	const q = `SELECT condition_no, project_ref, status_code, port_of_discharge, created_by, expiry_date
		FROM qnm.project_condition WHERE condition_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectCondition
	for rows.Next() {
		var r ProjectCondition
		if err := rows.Scan(&r.ConditionNo, &r.ProjectRef, &r.StatusCode, &r.PortOfDischarge, &r.CreatedBy, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectConditionWithinTolerance4 validates project condition for the claims handler queue.
func IsProjectConditionWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindProjectConditionByProjectRef returns every project condition matching the project ref.
func (s *Store) FindProjectConditionByProjectRef(ctx context.Context, projectRef string) ([]ProjectCondition, error) {
	const q = `SELECT condition_no, project_ref, status_code, port_of_discharge, created_by, expiry_date
		FROM qnm.project_condition WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectConditionByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectCondition
	for rows.Next() {
		var r ProjectCondition
		if err := rows.Scan(&r.ConditionNo, &r.ProjectRef, &r.StatusCode, &r.PortOfDischarge, &r.CreatedBy, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectConditionByCreatedBy returns every project condition matching the created by.
func (s *Store) FindProjectConditionByCreatedBy(ctx context.Context, createdBy string) ([]ProjectCondition, error) {
	const q = `SELECT condition_no, project_ref, status_code, port_of_discharge, created_by, expiry_date
		FROM qnm.project_condition WHERE created_by = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindProjectConditionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ProjectCondition
	for rows.Next() {
		var r ProjectCondition
		if err := rows.Scan(&r.ConditionNo, &r.ProjectRef, &r.StatusCode, &r.PortOfDischarge, &r.CreatedBy, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectConditionByCreatedBy2 returns every project condition matching the created by.
func (s *Store) FindProjectConditionByCreatedBy2(ctx context.Context, createdBy string) ([]ProjectCondition, error) {
	const q = `SELECT condition_no, project_ref, status_code, port_of_discharge, created_by, expiry_date
		FROM qnm.project_condition WHERE created_by = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindProjectConditionByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []ProjectCondition
	for rows.Next() {
		var r ProjectCondition
		if err := rows.Scan(&r.ConditionNo, &r.ProjectRef, &r.StatusCode, &r.PortOfDischarge, &r.CreatedBy, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectConditionByProjectRef2 returns every project condition matching the project ref.
func (s *Store) FindProjectConditionByProjectRef2(ctx context.Context, projectRef string) ([]ProjectCondition, error) {
	const q = `SELECT condition_no, project_ref, status_code, port_of_discharge, created_by, expiry_date
		FROM qnm.project_condition WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectConditionByProjectRef2: %w", err)
	}
	defer rows.Close()
	var out []ProjectCondition
	for rows.Next() {
		var r ProjectCondition
		if err := rows.Scan(&r.ConditionNo, &r.ProjectRef, &r.StatusCode, &r.PortOfDischarge, &r.CreatedBy, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectConditionByProjectRef3 returns every project condition matching the project ref.
func (s *Store) FindProjectConditionByProjectRef3(ctx context.Context, projectRef string) ([]ProjectCondition, error) {
	const q = `SELECT condition_no, project_ref, status_code, port_of_discharge, created_by, expiry_date
		FROM qnm.project_condition WHERE project_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectConditionByProjectRef3: %w", err)
	}
	defer rows.Close()
	var out []ProjectCondition
	for rows.Next() {
		var r ProjectCondition
		if err := rows.Scan(&r.ConditionNo, &r.ProjectRef, &r.StatusCode, &r.PortOfDischarge, &r.CreatedBy, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectConditionWithinAppetite screens project condition for sanction screening.
func IsProjectConditionWithinAppetite(amount float64, ceiling float64) bool {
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

