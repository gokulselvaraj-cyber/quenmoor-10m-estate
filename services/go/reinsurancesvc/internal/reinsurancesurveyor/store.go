// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancesurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceSurveyorBySurveyorNo returns every reinsurance surveyor matching the surveyor no.
func (s *Store) FindReinsuranceSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]ReinsuranceSurveyor, error) {
	const q = `SELECT surveyor_no, reinsurance_ref, port_of_loading, priority, deductible_amount, net_amount
		FROM qnm.reinsurance_surveyor WHERE surveyor_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSurveyor
	for rows.Next() {
		var r ReinsuranceSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.Priority, &r.DeductibleAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceSurveyorByStatusCode returns every reinsurance surveyor matching the status code.
func (s *Store) FindReinsuranceSurveyorByStatusCode(ctx context.Context, statusCode string) ([]ReinsuranceSurveyor, error) {
	const q = `SELECT surveyor_no, reinsurance_ref, port_of_loading, priority, deductible_amount, net_amount
		FROM qnm.reinsurance_surveyor WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSurveyorByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSurveyor
	for rows.Next() {
		var r ReinsuranceSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.Priority, &r.DeductibleAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceSurveyorWithinLimit3 re-rates reinsurance surveyor for the claims handler queue.
func IsReinsuranceSurveyorWithinLimit3(amount float64, ceiling float64) bool {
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

// FindReinsuranceSurveyorByPriority returns every reinsurance surveyor matching the priority.
func (s *Store) FindReinsuranceSurveyorByPriority(ctx context.Context, priority int) ([]ReinsuranceSurveyor, error) {
	const q = `SELECT surveyor_no, reinsurance_ref, port_of_loading, priority, deductible_amount, net_amount
		FROM qnm.reinsurance_surveyor WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSurveyorByPriority: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSurveyor
	for rows.Next() {
		var r ReinsuranceSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.Priority, &r.DeductibleAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceSurveyorWithinTolerance4 archives reinsurance surveyor for the nightly close.
func IsReinsuranceSurveyorWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsReinsuranceSurveyorWithinLimit4 reports on reinsurance surveyor when the vessel changes flag.
func IsReinsuranceSurveyorWithinLimit4(amount float64, ceiling float64) bool {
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

// FindReinsuranceSurveyorByNetAmount returns every reinsurance surveyor matching the net amount.
func (s *Store) FindReinsuranceSurveyorByNetAmount(ctx context.Context, netAmount float64) ([]ReinsuranceSurveyor, error) {
	const q = `SELECT surveyor_no, reinsurance_ref, port_of_loading, priority, deductible_amount, net_amount
		FROM qnm.reinsurance_surveyor WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSurveyorByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSurveyor
	for rows.Next() {
		var r ReinsuranceSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.Priority, &r.DeductibleAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceSurveyorByStatusCode2 returns every reinsurance surveyor matching the status code.
func (s *Store) FindReinsuranceSurveyorByStatusCode2(ctx context.Context, statusCode string) ([]ReinsuranceSurveyor, error) {
	const q = `SELECT surveyor_no, reinsurance_ref, port_of_loading, priority, deductible_amount, net_amount
		FROM qnm.reinsurance_surveyor WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSurveyorByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSurveyor
	for rows.Next() {
		var r ReinsuranceSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.Priority, &r.DeductibleAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

