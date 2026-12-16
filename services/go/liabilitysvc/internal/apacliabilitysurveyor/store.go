// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitysurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac liability surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilitySurveyorBySurveyorNo returns every apac liability surveyor matching the surveyor no.
func (s *Store) FindApacLiabilitySurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]ApacLiabilitySurveyor, error) {
	const q = `SELECT surveyor_no, liability_ref, priority, reserve_amount, remarks, voyage_ref
		FROM qnm.apac_liability_surveyor WHERE surveyor_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilitySurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilitySurveyor
	for rows.Next() {
		var r ApacLiabilitySurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.LiabilityRef, &r.Priority, &r.ReserveAmount, &r.Remarks, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilitySurveyorWithinTolerance3 archives apac liability surveyor for sanction screening.
func IsApacLiabilitySurveyorWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindApacLiabilitySurveyorByRemarks returns every apac liability surveyor matching the remarks.
func (s *Store) FindApacLiabilitySurveyorByRemarks(ctx context.Context, remarks string) ([]ApacLiabilitySurveyor, error) {
	const q = `SELECT surveyor_no, liability_ref, priority, reserve_amount, remarks, voyage_ref
		FROM qnm.apac_liability_surveyor WHERE remarks = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilitySurveyorByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilitySurveyor
	for rows.Next() {
		var r ApacLiabilitySurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.LiabilityRef, &r.Priority, &r.ReserveAmount, &r.Remarks, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilitySurveyorWithinLimit2 extracts apac liability surveyor when the surveyor report arrives.
func IsApacLiabilitySurveyorWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacLiabilitySurveyorWithinAppetite7 enriches apac liability surveyor ahead of the audit cut-off.
func IsApacLiabilitySurveyorWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsApacLiabilitySurveyorWithinLimit3 archives apac liability surveyor when the surveyor report arrives.
func IsApacLiabilitySurveyorWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacLiabilitySurveyorWithinTolerance4 flags apac liability surveyor once the treaty year rolls over.
func IsApacLiabilitySurveyorWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacLiabilitySurveyorWithinLimit4 posts apac liability surveyor for the claims handler queue.
func IsApacLiabilitySurveyorWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

