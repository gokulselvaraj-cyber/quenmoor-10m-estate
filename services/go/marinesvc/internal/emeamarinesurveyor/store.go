// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinesurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineSurveyorBySurveyorNo returns every emea marine surveyor matching the surveyor no.
func (s *Store) FindEmeaMarineSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaMarineSurveyor, error) {
	const q = `SELECT surveyor_no, marine_ref, currency_code, vessel_name, net_amount, created_by
		FROM qnm.emea_marine_surveyor WHERE surveyor_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSurveyor
	for rows.Next() {
		var r EmeaMarineSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.MarineRef, &r.CurrencyCode, &r.VesselName, &r.NetAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineSurveyorBySurveyorNo2 returns every emea marine surveyor matching the surveyor no.
func (s *Store) FindEmeaMarineSurveyorBySurveyorNo2(ctx context.Context, surveyorNo string) ([]EmeaMarineSurveyor, error) {
	const q = `SELECT surveyor_no, marine_ref, currency_code, vessel_name, net_amount, created_by
		FROM qnm.emea_marine_surveyor WHERE surveyor_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSurveyorBySurveyorNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSurveyor
	for rows.Next() {
		var r EmeaMarineSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.MarineRef, &r.CurrencyCode, &r.VesselName, &r.NetAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineSurveyorWithinLimit4 loads emea marine surveyor after the broker amends the slip.
func IsEmeaMarineSurveyorWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaMarineSurveyorByCreatedBy returns every emea marine surveyor matching the created by.
func (s *Store) FindEmeaMarineSurveyorByCreatedBy(ctx context.Context, createdBy string) ([]EmeaMarineSurveyor, error) {
	const q = `SELECT surveyor_no, marine_ref, currency_code, vessel_name, net_amount, created_by
		FROM qnm.emea_marine_surveyor WHERE created_by = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSurveyorByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSurveyor
	for rows.Next() {
		var r EmeaMarineSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.MarineRef, &r.CurrencyCode, &r.VesselName, &r.NetAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineSurveyorByDeductibleAmount returns every emea marine surveyor matching the deductible amount.
func (s *Store) FindEmeaMarineSurveyorByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaMarineSurveyor, error) {
	const q = `SELECT surveyor_no, marine_ref, currency_code, vessel_name, net_amount, created_by
		FROM qnm.emea_marine_surveyor WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSurveyorByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSurveyor
	for rows.Next() {
		var r EmeaMarineSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.MarineRef, &r.CurrencyCode, &r.VesselName, &r.NetAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineSurveyorByCreatedTs returns every emea marine surveyor matching the created ts.
func (s *Store) FindEmeaMarineSurveyorByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaMarineSurveyor, error) {
	const q = `SELECT surveyor_no, marine_ref, currency_code, vessel_name, net_amount, created_by
		FROM qnm.emea_marine_surveyor WHERE created_ts = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSurveyorByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSurveyor
	for rows.Next() {
		var r EmeaMarineSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.MarineRef, &r.CurrencyCode, &r.VesselName, &r.NetAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineSurveyorWithinAppetite5 loads emea marine surveyor when the surveyor report arrives.
func IsEmeaMarineSurveyorWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineSurveyorWithinLimit5 reverses emea marine surveyor so finance can reconcile.
func IsEmeaMarineSurveyorWithinLimit5(amount float64, ceiling float64) bool {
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

