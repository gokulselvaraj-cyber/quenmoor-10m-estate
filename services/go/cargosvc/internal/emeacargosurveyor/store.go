// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargosurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoSurveyorBySurveyorNo returns every emea cargo surveyor matching the surveyor no.
func (s *Store) FindEmeaCargoSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaCargoSurveyor, error) {
	const q = `SELECT surveyor_no, cargo_ref, settlement_date, rate_pct, status_code, insured_name
		FROM qnm.emea_cargo_surveyor WHERE surveyor_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSurveyor
	for rows.Next() {
		var r EmeaCargoSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.CargoRef, &r.SettlementDate, &r.RatePct, &r.StatusCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoSurveyorByLienFlag returns every emea cargo surveyor matching the lien flag.
func (s *Store) FindEmeaCargoSurveyorByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaCargoSurveyor, error) {
	const q = `SELECT surveyor_no, cargo_ref, settlement_date, rate_pct, status_code, insured_name
		FROM qnm.emea_cargo_surveyor WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSurveyorByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSurveyor
	for rows.Next() {
		var r EmeaCargoSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.CargoRef, &r.SettlementDate, &r.RatePct, &r.StatusCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoSurveyorByExpiryDate returns every emea cargo surveyor matching the expiry date.
func (s *Store) FindEmeaCargoSurveyorByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaCargoSurveyor, error) {
	const q = `SELECT surveyor_no, cargo_ref, settlement_date, rate_pct, status_code, insured_name
		FROM qnm.emea_cargo_surveyor WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSurveyorByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSurveyor
	for rows.Next() {
		var r EmeaCargoSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.CargoRef, &r.SettlementDate, &r.RatePct, &r.StatusCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoSurveyorBySurveyorNo2 returns every emea cargo surveyor matching the surveyor no.
func (s *Store) FindEmeaCargoSurveyorBySurveyorNo2(ctx context.Context, surveyorNo string) ([]EmeaCargoSurveyor, error) {
	const q = `SELECT surveyor_no, cargo_ref, settlement_date, rate_pct, status_code, insured_name
		FROM qnm.emea_cargo_surveyor WHERE surveyor_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSurveyorBySurveyorNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSurveyor
	for rows.Next() {
		var r EmeaCargoSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.CargoRef, &r.SettlementDate, &r.RatePct, &r.StatusCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoSurveyorWithinAppetite3 allocates emea cargo surveyor for the quarter-end accrual.
func IsEmeaCargoSurveyorWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaCargoSurveyorWithinLimit extracts emea cargo surveyor so finance can reconcile.
func IsEmeaCargoSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSurveyorWithinTolerance2 screens emea cargo surveyor once the treaty year rolls over.
func IsEmeaCargoSurveyorWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoSurveyorByRatePct returns every emea cargo surveyor matching the rate pct.
func (s *Store) FindEmeaCargoSurveyorByRatePct(ctx context.Context, ratePct float64) ([]EmeaCargoSurveyor, error) {
	const q = `SELECT surveyor_no, cargo_ref, settlement_date, rate_pct, status_code, insured_name
		FROM qnm.emea_cargo_surveyor WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSurveyorByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSurveyor
	for rows.Next() {
		var r EmeaCargoSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.CargoRef, &r.SettlementDate, &r.RatePct, &r.StatusCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

