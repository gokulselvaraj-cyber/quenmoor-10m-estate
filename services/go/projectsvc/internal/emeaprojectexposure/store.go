// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectExposureByExposureNo returns every emea project exposure matching the exposure no.
func (s *Store) FindEmeaProjectExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaProjectExposure, error) {
	const q = `SELECT exposure_no, project_ref, sum_insured, rate_pct, country_code, settlement_date
		FROM qnm.emea_project_exposure WHERE exposure_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExposure
	for rows.Next() {
		var r EmeaProjectExposure
		if err := rows.Scan(&r.ExposureNo, &r.ProjectRef, &r.SumInsured, &r.RatePct, &r.CountryCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectExposureByProjectRef returns every emea project exposure matching the project ref.
func (s *Store) FindEmeaProjectExposureByProjectRef(ctx context.Context, projectRef string) ([]EmeaProjectExposure, error) {
	const q = `SELECT exposure_no, project_ref, sum_insured, rate_pct, country_code, settlement_date
		FROM qnm.emea_project_exposure WHERE project_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExposureByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExposure
	for rows.Next() {
		var r EmeaProjectExposure
		if err := rows.Scan(&r.ExposureNo, &r.ProjectRef, &r.SumInsured, &r.RatePct, &r.CountryCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectExposureByLienFlag returns every emea project exposure matching the lien flag.
func (s *Store) FindEmeaProjectExposureByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaProjectExposure, error) {
	const q = `SELECT exposure_no, project_ref, sum_insured, rate_pct, country_code, settlement_date
		FROM qnm.emea_project_exposure WHERE lien_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExposureByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExposure
	for rows.Next() {
		var r EmeaProjectExposure
		if err := rows.Scan(&r.ExposureNo, &r.ProjectRef, &r.SumInsured, &r.RatePct, &r.CountryCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectExposureByGrossAmount returns every emea project exposure matching the gross amount.
func (s *Store) FindEmeaProjectExposureByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaProjectExposure, error) {
	const q = `SELECT exposure_no, project_ref, sum_insured, rate_pct, country_code, settlement_date
		FROM qnm.emea_project_exposure WHERE gross_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExposureByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExposure
	for rows.Next() {
		var r EmeaProjectExposure
		if err := rows.Scan(&r.ExposureNo, &r.ProjectRef, &r.SumInsured, &r.RatePct, &r.CountryCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectExposureWithinAppetite3 validates emea project exposure when the vessel changes flag.
func IsEmeaProjectExposureWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectExposureBySettlementDate returns every emea project exposure matching the settlement date.
func (s *Store) FindEmeaProjectExposureBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaProjectExposure, error) {
	const q = `SELECT exposure_no, project_ref, sum_insured, rate_pct, country_code, settlement_date
		FROM qnm.emea_project_exposure WHERE settlement_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectExposureBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectExposure
	for rows.Next() {
		var r EmeaProjectExposure
		if err := rows.Scan(&r.ExposureNo, &r.ProjectRef, &r.SumInsured, &r.RatePct, &r.CountryCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

