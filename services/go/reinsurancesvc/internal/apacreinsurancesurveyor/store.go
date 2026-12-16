// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancesurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac reinsurance surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceSurveyorBySurveyorNo returns every apac reinsurance surveyor matching the surveyor no.
func (s *Store) FindApacReinsuranceSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]ApacReinsuranceSurveyor, error) {
	const q = `SELECT surveyor_no, reinsurance_ref, port_of_discharge, country_code, vessel_name, priority
		FROM qnm.apac_reinsurance_surveyor WHERE surveyor_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceSurveyor
	for rows.Next() {
		var r ApacReinsuranceSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ReinsuranceRef, &r.PortOfDischarge, &r.CountryCode, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceSurveyorByReinsuranceRef returns every apac reinsurance surveyor matching the reinsurance ref.
func (s *Store) FindApacReinsuranceSurveyorByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ApacReinsuranceSurveyor, error) {
	const q = `SELECT surveyor_no, reinsurance_ref, port_of_discharge, country_code, vessel_name, priority
		FROM qnm.apac_reinsurance_surveyor WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceSurveyorByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceSurveyor
	for rows.Next() {
		var r ApacReinsuranceSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ReinsuranceRef, &r.PortOfDischarge, &r.CountryCode, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceSurveyorByPriority returns every apac reinsurance surveyor matching the priority.
func (s *Store) FindApacReinsuranceSurveyorByPriority(ctx context.Context, priority int) ([]ApacReinsuranceSurveyor, error) {
	const q = `SELECT surveyor_no, reinsurance_ref, port_of_discharge, country_code, vessel_name, priority
		FROM qnm.apac_reinsurance_surveyor WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceSurveyorByPriority: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceSurveyor
	for rows.Next() {
		var r ApacReinsuranceSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ReinsuranceRef, &r.PortOfDischarge, &r.CountryCode, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceSurveyorWithinAppetite7 reverses apac reinsurance surveyor ahead of the audit cut-off.
func IsApacReinsuranceSurveyorWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceSurveyorWithinLimit2 extracts apac reinsurance surveyor when the surveyor report arrives.
func IsApacReinsuranceSurveyorWithinLimit2(amount float64, ceiling float64) bool {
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

