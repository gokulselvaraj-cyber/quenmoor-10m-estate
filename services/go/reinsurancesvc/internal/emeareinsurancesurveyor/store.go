// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancesurveyor

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea reinsurance surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceSurveyorBySurveyorNo returns every emea reinsurance surveyor matching the surveyor no.
func (s *Store) FindEmeaReinsuranceSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaReinsuranceSurveyor, error) {
	const q = `SELECT surveyor_no, reinsurance_ref, status_code, approved_flag, port_of_discharge, treaty_ref
		FROM qnm.emea_reinsurance_surveyor WHERE surveyor_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSurveyor
	for rows.Next() {
		var r EmeaReinsuranceSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ReinsuranceRef, &r.StatusCode, &r.ApprovedFlag, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceSurveyorByStatusCode returns every emea reinsurance surveyor matching the status code.
func (s *Store) FindEmeaReinsuranceSurveyorByStatusCode(ctx context.Context, statusCode string) ([]EmeaReinsuranceSurveyor, error) {
	const q = `SELECT surveyor_no, reinsurance_ref, status_code, approved_flag, port_of_discharge, treaty_ref
		FROM qnm.emea_reinsurance_surveyor WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSurveyorByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSurveyor
	for rows.Next() {
		var r EmeaReinsuranceSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ReinsuranceRef, &r.StatusCode, &r.ApprovedFlag, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

