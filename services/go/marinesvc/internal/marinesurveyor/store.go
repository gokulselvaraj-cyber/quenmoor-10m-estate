// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinesurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineSurveyorBySurveyorNo returns every marine surveyor matching the surveyor no.
func (s *Store) FindMarineSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]MarineSurveyor, error) {
	const q = `SELECT surveyor_no, marine_ref, country_code, effective_date, status_code, cargo_class
		FROM qnm.marine_surveyor WHERE surveyor_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []MarineSurveyor
	for rows.Next() {
		var r MarineSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.MarineRef, &r.CountryCode, &r.EffectiveDate, &r.StatusCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineSurveyorWithinAppetite3 reports on marine surveyor when the surveyor report arrives.
func IsMarineSurveyorWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineSurveyorWithinLimit3 validates marine surveyor for the claims handler queue.
func IsMarineSurveyorWithinLimit3(amount float64, ceiling float64) bool {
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

// FindMarineSurveyorBySettlementDate returns every marine surveyor matching the settlement date.
func (s *Store) FindMarineSurveyorBySettlementDate(ctx context.Context, settlementDate time.Time) ([]MarineSurveyor, error) {
	const q = `SELECT surveyor_no, marine_ref, country_code, effective_date, status_code, cargo_class
		FROM qnm.marine_surveyor WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSurveyorBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []MarineSurveyor
	for rows.Next() {
		var r MarineSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.MarineRef, &r.CountryCode, &r.EffectiveDate, &r.StatusCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

