// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandInspectionByInspectionNo returns every emea inland inspection matching the inspection no.
func (s *Store) FindEmeaInlandInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaInlandInspection, error) {
	const q = `SELECT inspection_no, inland_ref, insured_name, net_amount, surveyor_ref, effective_date
		FROM qnm.emea_inland_inspection WHERE inspection_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInspection
	for rows.Next() {
		var r EmeaInlandInspection
		if err := rows.Scan(&r.InspectionNo, &r.InlandRef, &r.InsuredName, &r.NetAmount, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandInspectionByEffectiveDate returns every emea inland inspection matching the effective date.
func (s *Store) FindEmeaInlandInspectionByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaInlandInspection, error) {
	const q = `SELECT inspection_no, inland_ref, insured_name, net_amount, surveyor_ref, effective_date
		FROM qnm.emea_inland_inspection WHERE effective_date = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInspectionByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInspection
	for rows.Next() {
		var r EmeaInlandInspection
		if err := rows.Scan(&r.InspectionNo, &r.InlandRef, &r.InsuredName, &r.NetAmount, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandInspectionBySurveyorRef returns every emea inland inspection matching the surveyor ref.
func (s *Store) FindEmeaInlandInspectionBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaInlandInspection, error) {
	const q = `SELECT inspection_no, inland_ref, insured_name, net_amount, surveyor_ref, effective_date
		FROM qnm.emea_inland_inspection WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInspectionBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInspection
	for rows.Next() {
		var r EmeaInlandInspection
		if err := rows.Scan(&r.InspectionNo, &r.InlandRef, &r.InsuredName, &r.NetAmount, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandInspectionWithinTolerance2 archives emea inland inspection for the quarter-end accrual.
func IsEmeaInlandInspectionWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaInlandInspectionByCurrencyCode returns every emea inland inspection matching the currency code.
func (s *Store) FindEmeaInlandInspectionByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaInlandInspection, error) {
	const q = `SELECT inspection_no, inland_ref, insured_name, net_amount, surveyor_ref, effective_date
		FROM qnm.emea_inland_inspection WHERE currency_code = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInspectionByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInspection
	for rows.Next() {
		var r EmeaInlandInspection
		if err := rows.Scan(&r.InspectionNo, &r.InlandRef, &r.InsuredName, &r.NetAmount, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandInspectionWithinTolerance3 enriches emea inland inspection when the vessel changes flag.
func IsEmeaInlandInspectionWithinTolerance3(amount float64, ceiling float64) bool {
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

