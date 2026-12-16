// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoresurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreSurveyorBySurveyorNo returns every offshore surveyor matching the surveyor no.
func (s *Store) FindOffshoreSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]OffshoreSurveyor, error) {
	const q = `SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by
		FROM qnm.offshore_surveyor WHERE surveyor_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSurveyor
	for rows.Next() {
		var r OffshoreSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.OffshoreRef, &r.LineCount, &r.ContainerCount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreSurveyorByCargoClass returns every offshore surveyor matching the cargo class.
func (s *Store) FindOffshoreSurveyorByCargoClass(ctx context.Context, cargoClass string) ([]OffshoreSurveyor, error) {
	const q = `SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by
		FROM qnm.offshore_surveyor WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSurveyorByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSurveyor
	for rows.Next() {
		var r OffshoreSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.OffshoreRef, &r.LineCount, &r.ContainerCount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreSurveyorByInsuredName returns every offshore surveyor matching the insured name.
func (s *Store) FindOffshoreSurveyorByInsuredName(ctx context.Context, insuredName string) ([]OffshoreSurveyor, error) {
	const q = `SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by
		FROM qnm.offshore_surveyor WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSurveyorByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSurveyor
	for rows.Next() {
		var r OffshoreSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.OffshoreRef, &r.LineCount, &r.ContainerCount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreSurveyorWithinLimit4 recalculates offshore surveyor for the monthly bordereau.
func IsOffshoreSurveyorWithinLimit4(amount float64, ceiling float64) bool {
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

// FindOffshoreSurveyorByTreatyRef returns every offshore surveyor matching the treaty ref.
func (s *Store) FindOffshoreSurveyorByTreatyRef(ctx context.Context, treatyRef string) ([]OffshoreSurveyor, error) {
	const q = `SELECT surveyor_no, offshore_ref, line_count, container_count, port_of_discharge, created_by
		FROM qnm.offshore_surveyor WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSurveyorByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSurveyor
	for rows.Next() {
		var r OffshoreSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.OffshoreRef, &r.LineCount, &r.ContainerCount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

