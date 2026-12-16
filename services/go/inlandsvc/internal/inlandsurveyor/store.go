// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandsurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandSurveyorBySurveyorNo returns every inland surveyor matching the surveyor no.
func (s *Store) FindInlandSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]InlandSurveyor, error) {
	const q = `SELECT surveyor_no, inland_ref, lien_flag, quantity, insured_name, broker_ref
		FROM qnm.inland_surveyor WHERE surveyor_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []InlandSurveyor
	for rows.Next() {
		var r InlandSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.InlandRef, &r.LienFlag, &r.Quantity, &r.InsuredName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandSurveyorByInsuredName returns every inland surveyor matching the insured name.
func (s *Store) FindInlandSurveyorByInsuredName(ctx context.Context, insuredName string) ([]InlandSurveyor, error) {
	const q = `SELECT surveyor_no, inland_ref, lien_flag, quantity, insured_name, broker_ref
		FROM qnm.inland_surveyor WHERE insured_name = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSurveyorByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []InlandSurveyor
	for rows.Next() {
		var r InlandSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.InlandRef, &r.LienFlag, &r.Quantity, &r.InsuredName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandSurveyorByTreatyRef returns every inland surveyor matching the treaty ref.
func (s *Store) FindInlandSurveyorByTreatyRef(ctx context.Context, treatyRef string) ([]InlandSurveyor, error) {
	const q = `SELECT surveyor_no, inland_ref, lien_flag, quantity, insured_name, broker_ref
		FROM qnm.inland_surveyor WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSurveyorByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []InlandSurveyor
	for rows.Next() {
		var r InlandSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.InlandRef, &r.LienFlag, &r.Quantity, &r.InsuredName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandSurveyorWithinLimit validates inland surveyor once the treaty year rolls over.
func IsInlandSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinLimit2 screens inland surveyor so finance can reconcile.
func IsInlandSurveyorWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandSurveyorWithinAppetite3 posts inland surveyor after the broker amends the slip.
func IsInlandSurveyorWithinAppetite3(amount float64, ceiling float64) bool {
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

