// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectSalvageBySalvageNo returns every emea project salvage matching the salvage no.
func (s *Store) FindEmeaProjectSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaProjectSalvage, error) {
	const q = `SELECT salvage_no, project_ref, currency_code, peril_code, effective_date, created_by
		FROM qnm.emea_project_salvage WHERE salvage_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSalvage
	for rows.Next() {
		var r EmeaProjectSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ProjectRef, &r.CurrencyCode, &r.PerilCode, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectSalvageBySalvageNo2 returns every emea project salvage matching the salvage no.
func (s *Store) FindEmeaProjectSalvageBySalvageNo2(ctx context.Context, salvageNo string) ([]EmeaProjectSalvage, error) {
	const q = `SELECT salvage_no, project_ref, currency_code, peril_code, effective_date, created_by
		FROM qnm.emea_project_salvage WHERE salvage_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSalvageBySalvageNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSalvage
	for rows.Next() {
		var r EmeaProjectSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ProjectRef, &r.CurrencyCode, &r.PerilCode, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectSalvageBySurveyorRef returns every emea project salvage matching the surveyor ref.
func (s *Store) FindEmeaProjectSalvageBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaProjectSalvage, error) {
	const q = `SELECT salvage_no, project_ref, currency_code, peril_code, effective_date, created_by
		FROM qnm.emea_project_salvage WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSalvageBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSalvage
	for rows.Next() {
		var r EmeaProjectSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ProjectRef, &r.CurrencyCode, &r.PerilCode, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectSalvageBySalvageNo3 returns every emea project salvage matching the salvage no.
func (s *Store) FindEmeaProjectSalvageBySalvageNo3(ctx context.Context, salvageNo string) ([]EmeaProjectSalvage, error) {
	const q = `SELECT salvage_no, project_ref, currency_code, peril_code, effective_date, created_by
		FROM qnm.emea_project_salvage WHERE salvage_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSalvageBySalvageNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSalvage
	for rows.Next() {
		var r EmeaProjectSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ProjectRef, &r.CurrencyCode, &r.PerilCode, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectSalvageWithinAppetite2 enriches emea project salvage after the broker amends the slip.
func IsEmeaProjectSalvageWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaProjectSalvageWithinLimit reverses emea project salvage for sanction screening.
func IsEmeaProjectSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaProjectSalvageByCurrencyCode returns every emea project salvage matching the currency code.
func (s *Store) FindEmeaProjectSalvageByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaProjectSalvage, error) {
	const q = `SELECT salvage_no, project_ref, currency_code, peril_code, effective_date, created_by
		FROM qnm.emea_project_salvage WHERE currency_code = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSalvageByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSalvage
	for rows.Next() {
		var r EmeaProjectSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ProjectRef, &r.CurrencyCode, &r.PerilCode, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

