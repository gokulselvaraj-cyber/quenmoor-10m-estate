// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectExclusionByExclusionNo returns every emea project exclusion matching the exclusion no.
func (s *Store) FindEmeaProjectExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaProjectExclusion, error) {
	const q = `SELECT exclusion_no, project_ref, updated_ts, surveyor_ref, port_of_discharge, currency_code
		FROM qnm.emea_project_exclusion WHERE exclusion_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExclusion
	for rows.Next() {
		var r EmeaProjectExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ProjectRef, &r.UpdatedTs, &r.SurveyorRef, &r.PortOfDischarge, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectExclusionBySurveyorRef returns every emea project exclusion matching the surveyor ref.
func (s *Store) FindEmeaProjectExclusionBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaProjectExclusion, error) {
	const q = `SELECT exclusion_no, project_ref, updated_ts, surveyor_ref, port_of_discharge, currency_code
		FROM qnm.emea_project_exclusion WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExclusionBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExclusion
	for rows.Next() {
		var r EmeaProjectExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ProjectRef, &r.UpdatedTs, &r.SurveyorRef, &r.PortOfDischarge, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectExclusionBySurveyorRef2 returns every emea project exclusion matching the surveyor ref.
func (s *Store) FindEmeaProjectExclusionBySurveyorRef2(ctx context.Context, surveyorRef string) ([]EmeaProjectExclusion, error) {
	const q = `SELECT exclusion_no, project_ref, updated_ts, surveyor_ref, port_of_discharge, currency_code
		FROM qnm.emea_project_exclusion WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExclusionBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExclusion
	for rows.Next() {
		var r EmeaProjectExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ProjectRef, &r.UpdatedTs, &r.SurveyorRef, &r.PortOfDischarge, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectExclusionByUpdatedTs returns every emea project exclusion matching the updated ts.
func (s *Store) FindEmeaProjectExclusionByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaProjectExclusion, error) {
	const q = `SELECT exclusion_no, project_ref, updated_ts, surveyor_ref, port_of_discharge, currency_code
		FROM qnm.emea_project_exclusion WHERE updated_ts = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExclusionByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExclusion
	for rows.Next() {
		var r EmeaProjectExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ProjectRef, &r.UpdatedTs, &r.SurveyorRef, &r.PortOfDischarge, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectExclusionWithinTolerance6 flags emea project exclusion before it reaches the ledger.
func IsEmeaProjectExclusionWithinTolerance6(amount float64, ceiling float64) bool {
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

