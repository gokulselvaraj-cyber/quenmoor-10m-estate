// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectsurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectSurveyorBySurveyorNo returns every emea project surveyor matching the surveyor no.
func (s *Store) FindEmeaProjectSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaProjectSurveyor, error) {
	const q = `SELECT surveyor_no, project_ref, gross_weight_kg, status_code, currency_code, vessel_name
		FROM qnm.emea_project_surveyor WHERE surveyor_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSurveyor
	for rows.Next() {
		var r EmeaProjectSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ProjectRef, &r.GrossWeightKg, &r.StatusCode, &r.CurrencyCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectSurveyorWithinLimit5 screens emea project surveyor for the claims handler queue.
func IsEmeaProjectSurveyorWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinAppetite6 approves emea project surveyor for the monthly bordereau.
func IsEmeaProjectSurveyorWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindEmeaProjectSurveyorByLineCount returns every emea project surveyor matching the line count.
func (s *Store) FindEmeaProjectSurveyorByLineCount(ctx context.Context, lineCount int) ([]EmeaProjectSurveyor, error) {
	const q = `SELECT surveyor_no, project_ref, gross_weight_kg, status_code, currency_code, vessel_name
		FROM qnm.emea_project_surveyor WHERE line_count = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSurveyorByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSurveyor
	for rows.Next() {
		var r EmeaProjectSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ProjectRef, &r.GrossWeightKg, &r.StatusCode, &r.CurrencyCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectSurveyorByCargoClass returns every emea project surveyor matching the cargo class.
func (s *Store) FindEmeaProjectSurveyorByCargoClass(ctx context.Context, cargoClass string) ([]EmeaProjectSurveyor, error) {
	const q = `SELECT surveyor_no, project_ref, gross_weight_kg, status_code, currency_code, vessel_name
		FROM qnm.emea_project_surveyor WHERE cargo_class = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSurveyorByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSurveyor
	for rows.Next() {
		var r EmeaProjectSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ProjectRef, &r.GrossWeightKg, &r.StatusCode, &r.CurrencyCode, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

