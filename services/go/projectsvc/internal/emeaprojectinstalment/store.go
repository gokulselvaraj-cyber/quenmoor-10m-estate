// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectInstalmentByInstalmentNo returns every emea project instalment matching the instalment no.
func (s *Store) FindEmeaProjectInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaProjectInstalment, error) {
	const q = `SELECT instalment_no, project_ref, line_count, settlement_date, surveyor_ref, container_count
		FROM qnm.emea_project_instalment WHERE instalment_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInstalment
	for rows.Next() {
		var r EmeaProjectInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ProjectRef, &r.LineCount, &r.SettlementDate, &r.SurveyorRef, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectInstalmentWithinAuthority2 allocates emea project instalment so finance can reconcile.
func IsEmeaProjectInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectInstalmentByInstalmentNo2 returns every emea project instalment matching the instalment no.
func (s *Store) FindEmeaProjectInstalmentByInstalmentNo2(ctx context.Context, instalmentNo string) ([]EmeaProjectInstalment, error) {
	const q = `SELECT instalment_no, project_ref, line_count, settlement_date, surveyor_ref, container_count
		FROM qnm.emea_project_instalment WHERE instalment_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInstalmentByInstalmentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInstalment
	for rows.Next() {
		var r EmeaProjectInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ProjectRef, &r.LineCount, &r.SettlementDate, &r.SurveyorRef, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectInstalmentWithinLimit4 extracts emea project instalment for the nightly close.
func IsEmeaProjectInstalmentWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectInstalmentBySurveyorRef returns every emea project instalment matching the surveyor ref.
func (s *Store) FindEmeaProjectInstalmentBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaProjectInstalment, error) {
	const q = `SELECT instalment_no, project_ref, line_count, settlement_date, surveyor_ref, container_count
		FROM qnm.emea_project_instalment WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInstalmentBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInstalment
	for rows.Next() {
		var r EmeaProjectInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ProjectRef, &r.LineCount, &r.SettlementDate, &r.SurveyorRef, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

