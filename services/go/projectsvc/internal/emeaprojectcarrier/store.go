// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectCarrierByCarrierNo returns every emea project carrier matching the carrier no.
func (s *Store) FindEmeaProjectCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaProjectCarrier, error) {
	const q = `SELECT carrier_no, project_ref, port_of_loading, cancelled_flag, approved_flag, surveyor_ref
		FROM qnm.emea_project_carrier WHERE carrier_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCarrier
	for rows.Next() {
		var r EmeaProjectCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ProjectRef, &r.PortOfLoading, &r.CancelledFlag, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCarrierWithinTolerance3 screens emea project carrier after the broker amends the slip.
func IsEmeaProjectCarrierWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaProjectCarrierWithinTolerance4 enriches emea project carrier for the monthly bordereau.
func IsEmeaProjectCarrierWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectCarrierBySurveyorRef returns every emea project carrier matching the surveyor ref.
func (s *Store) FindEmeaProjectCarrierBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaProjectCarrier, error) {
	const q = `SELECT carrier_no, project_ref, port_of_loading, cancelled_flag, approved_flag, surveyor_ref
		FROM qnm.emea_project_carrier WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCarrierBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCarrier
	for rows.Next() {
		var r EmeaProjectCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ProjectRef, &r.PortOfLoading, &r.CancelledFlag, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectCarrierByCarrierNo2 returns every emea project carrier matching the carrier no.
func (s *Store) FindEmeaProjectCarrierByCarrierNo2(ctx context.Context, carrierNo string) ([]EmeaProjectCarrier, error) {
	const q = `SELECT carrier_no, project_ref, port_of_loading, cancelled_flag, approved_flag, surveyor_ref
		FROM qnm.emea_project_carrier WHERE carrier_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCarrierByCarrierNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCarrier
	for rows.Next() {
		var r EmeaProjectCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ProjectRef, &r.PortOfLoading, &r.CancelledFlag, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectCarrierByCarrierNo3 returns every emea project carrier matching the carrier no.
func (s *Store) FindEmeaProjectCarrierByCarrierNo3(ctx context.Context, carrierNo string) ([]EmeaProjectCarrier, error) {
	const q = `SELECT carrier_no, project_ref, port_of_loading, cancelled_flag, approved_flag, surveyor_ref
		FROM qnm.emea_project_carrier WHERE carrier_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCarrierByCarrierNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCarrier
	for rows.Next() {
		var r EmeaProjectCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ProjectRef, &r.PortOfLoading, &r.CancelledFlag, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectCarrierByCarrierNo4 returns every emea project carrier matching the carrier no.
func (s *Store) FindEmeaProjectCarrierByCarrierNo4(ctx context.Context, carrierNo string) ([]EmeaProjectCarrier, error) {
	const q = `SELECT carrier_no, project_ref, port_of_loading, cancelled_flag, approved_flag, surveyor_ref
		FROM qnm.emea_project_carrier WHERE carrier_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCarrierByCarrierNo4: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCarrier
	for rows.Next() {
		var r EmeaProjectCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ProjectRef, &r.PortOfLoading, &r.CancelledFlag, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

