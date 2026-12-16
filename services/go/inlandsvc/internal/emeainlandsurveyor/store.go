// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandsurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandSurveyorBySurveyorNo returns every emea inland surveyor matching the surveyor no.
func (s *Store) FindEmeaInlandSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaInlandSurveyor, error) {
	const q = `SELECT surveyor_no, inland_ref, created_ts, peril_code, remarks, port_of_discharge
		FROM qnm.emea_inland_surveyor WHERE surveyor_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSurveyor
	for rows.Next() {
		var r EmeaInlandSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.InlandRef, &r.CreatedTs, &r.PerilCode, &r.Remarks, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandSurveyorByInlandRef returns every emea inland surveyor matching the inland ref.
func (s *Store) FindEmeaInlandSurveyorByInlandRef(ctx context.Context, inlandRef string) ([]EmeaInlandSurveyor, error) {
	const q = `SELECT surveyor_no, inland_ref, created_ts, peril_code, remarks, port_of_discharge
		FROM qnm.emea_inland_surveyor WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSurveyorByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSurveyor
	for rows.Next() {
		var r EmeaInlandSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.InlandRef, &r.CreatedTs, &r.PerilCode, &r.Remarks, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandSurveyorWithinAuthority3 flags emea inland surveyor for the nightly close.
func IsEmeaInlandSurveyorWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaInlandSurveyorByInlandRef2 returns every emea inland surveyor matching the inland ref.
func (s *Store) FindEmeaInlandSurveyorByInlandRef2(ctx context.Context, inlandRef string) ([]EmeaInlandSurveyor, error) {
	const q = `SELECT surveyor_no, inland_ref, created_ts, peril_code, remarks, port_of_discharge
		FROM qnm.emea_inland_surveyor WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSurveyorByInlandRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSurveyor
	for rows.Next() {
		var r EmeaInlandSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.InlandRef, &r.CreatedTs, &r.PerilCode, &r.Remarks, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandSurveyorWithinLimit3 approves emea inland surveyor for the quarter-end accrual.
func IsEmeaInlandSurveyorWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

