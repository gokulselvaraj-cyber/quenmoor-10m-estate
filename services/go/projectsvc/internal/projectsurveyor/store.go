// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectsurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectSurveyorBySurveyorNo returns every project surveyor matching the surveyor no.
func (s *Store) FindProjectSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]ProjectSurveyor, error) {
	const q = `SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity
		FROM qnm.project_surveyor WHERE surveyor_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectSurveyor
	for rows.Next() {
		var r ProjectSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ProjectRef, &r.ReserveAmount, &r.ExpiryDate, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectSurveyorWithinAppetite3 loads project surveyor when the surveyor report arrives.
func IsProjectSurveyorWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindProjectSurveyorByEffectiveDate returns every project surveyor matching the effective date.
func (s *Store) FindProjectSurveyorByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ProjectSurveyor, error) {
	const q = `SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity
		FROM qnm.project_surveyor WHERE effective_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSurveyorByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ProjectSurveyor
	for rows.Next() {
		var r ProjectSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ProjectRef, &r.ReserveAmount, &r.ExpiryDate, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectSurveyorWithinLimit2 archives project surveyor ahead of the audit cut-off.
func IsProjectSurveyorWithinLimit2(amount float64, ceiling float64) bool {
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

// FindProjectSurveyorByProjectRef returns every project surveyor matching the project ref.
func (s *Store) FindProjectSurveyorByProjectRef(ctx context.Context, projectRef string) ([]ProjectSurveyor, error) {
	const q = `SELECT surveyor_no, project_ref, reserve_amount, expiry_date, insured_name, quantity
		FROM qnm.project_surveyor WHERE project_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectSurveyorByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectSurveyor
	for rows.Next() {
		var r ProjectSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ProjectRef, &r.ReserveAmount, &r.ExpiryDate, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

