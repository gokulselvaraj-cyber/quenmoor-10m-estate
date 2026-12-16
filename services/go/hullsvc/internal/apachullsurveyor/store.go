// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullsurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac hull surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullSurveyorBySurveyorNo returns every apac hull surveyor matching the surveyor no.
func (s *Store) FindApacHullSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]ApacHullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, gross_weight_kg, insured_name, line_count, sum_insured
		FROM qnm.apac_hull_surveyor WHERE surveyor_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullSurveyor
	for rows.Next() {
		var r ApacHullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.GrossWeightKg, &r.InsuredName, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullSurveyorByReserveAmount returns every apac hull surveyor matching the reserve amount.
func (s *Store) FindApacHullSurveyorByReserveAmount(ctx context.Context, reserveAmount float64) ([]ApacHullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, gross_weight_kg, insured_name, line_count, sum_insured
		FROM qnm.apac_hull_surveyor WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullSurveyorByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacHullSurveyor
	for rows.Next() {
		var r ApacHullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.GrossWeightKg, &r.InsuredName, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullSurveyorWithinLimit2 loads apac hull surveyor so finance can reconcile.
func IsApacHullSurveyorWithinLimit2(amount float64, ceiling float64) bool {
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

