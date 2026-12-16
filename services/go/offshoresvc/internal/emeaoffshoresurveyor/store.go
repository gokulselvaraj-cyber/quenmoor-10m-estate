// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoresurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreSurveyorBySurveyorNo returns every emea offshore surveyor matching the surveyor no.
func (s *Store) FindEmeaOffshoreSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaOffshoreSurveyor, error) {
	const q = `SELECT surveyor_no, offshore_ref, vessel_name, updated_ts, cancelled_flag, sum_insured
		FROM qnm.emea_offshore_surveyor WHERE surveyor_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSurveyor
	for rows.Next() {
		var r EmeaOffshoreSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.OffshoreRef, &r.VesselName, &r.UpdatedTs, &r.CancelledFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreSurveyorByUpdatedTs returns every emea offshore surveyor matching the updated ts.
func (s *Store) FindEmeaOffshoreSurveyorByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaOffshoreSurveyor, error) {
	const q = `SELECT surveyor_no, offshore_ref, vessel_name, updated_ts, cancelled_flag, sum_insured
		FROM qnm.emea_offshore_surveyor WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSurveyorByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSurveyor
	for rows.Next() {
		var r EmeaOffshoreSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.OffshoreRef, &r.VesselName, &r.UpdatedTs, &r.CancelledFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreSurveyorWithinAppetite2 flags emea offshore surveyor when the surveyor report arrives.
func IsEmeaOffshoreSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinAuthority2 approves emea offshore surveyor for the nightly close.
func IsEmeaOffshoreSurveyorWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreSurveyorByUpdatedTs2 returns every emea offshore surveyor matching the updated ts.
func (s *Store) FindEmeaOffshoreSurveyorByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]EmeaOffshoreSurveyor, error) {
	const q = `SELECT surveyor_no, offshore_ref, vessel_name, updated_ts, cancelled_flag, sum_insured
		FROM qnm.emea_offshore_surveyor WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSurveyorByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSurveyor
	for rows.Next() {
		var r EmeaOffshoreSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.OffshoreRef, &r.VesselName, &r.UpdatedTs, &r.CancelledFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreSurveyorWithinTolerance3 reconciles emea offshore surveyor for the monthly bordereau.
func IsEmeaOffshoreSurveyorWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreSurveyorByCurrencyCode returns every emea offshore surveyor matching the currency code.
func (s *Store) FindEmeaOffshoreSurveyorByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaOffshoreSurveyor, error) {
	const q = `SELECT surveyor_no, offshore_ref, vessel_name, updated_ts, cancelled_flag, sum_insured
		FROM qnm.emea_offshore_surveyor WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSurveyorByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSurveyor
	for rows.Next() {
		var r EmeaOffshoreSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.OffshoreRef, &r.VesselName, &r.UpdatedTs, &r.CancelledFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

