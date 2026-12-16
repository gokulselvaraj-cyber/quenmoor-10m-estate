// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitysurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilitySurveyorBySurveyorNo returns every emea liability surveyor matching the surveyor no.
func (s *Store) FindEmeaLiabilitySurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaLiabilitySurveyor, error) {
	const q = `SELECT surveyor_no, liability_ref, effective_date, line_count, created_by, sum_insured
		FROM qnm.emea_liability_surveyor WHERE surveyor_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilitySurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilitySurveyor
	for rows.Next() {
		var r EmeaLiabilitySurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.LiabilityRef, &r.EffectiveDate, &r.LineCount, &r.CreatedBy, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilitySurveyorByCreatedBy returns every emea liability surveyor matching the created by.
func (s *Store) FindEmeaLiabilitySurveyorByCreatedBy(ctx context.Context, createdBy string) ([]EmeaLiabilitySurveyor, error) {
	const q = `SELECT surveyor_no, liability_ref, effective_date, line_count, created_by, sum_insured
		FROM qnm.emea_liability_surveyor WHERE created_by = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilitySurveyorByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilitySurveyor
	for rows.Next() {
		var r EmeaLiabilitySurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.LiabilityRef, &r.EffectiveDate, &r.LineCount, &r.CreatedBy, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilitySurveyorWithinAppetite4 screens emea liability surveyor for the claims handler queue.
func IsEmeaLiabilitySurveyorWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

