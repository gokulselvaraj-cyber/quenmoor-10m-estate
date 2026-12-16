// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitysurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilitySurveyorBySurveyorNo returns every liability surveyor matching the surveyor no.
func (s *Store) FindLiabilitySurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]LiabilitySurveyor, error) {
	const q = `SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name
		FROM qnm.liability_surveyor WHERE surveyor_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySurveyor
	for rows.Next() {
		var r LiabilitySurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.LiabilityRef, &r.ApprovedFlag, &r.ReserveAmount, &r.SurveyorRef, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilitySurveyorByApprovedFlag returns every liability surveyor matching the approved flag.
func (s *Store) FindLiabilitySurveyorByApprovedFlag(ctx context.Context, approvedFlag bool) ([]LiabilitySurveyor, error) {
	const q = `SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name
		FROM qnm.liability_surveyor WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySurveyorByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySurveyor
	for rows.Next() {
		var r LiabilitySurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.LiabilityRef, &r.ApprovedFlag, &r.ReserveAmount, &r.SurveyorRef, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilitySurveyorByVesselName returns every liability surveyor matching the vessel name.
func (s *Store) FindLiabilitySurveyorByVesselName(ctx context.Context, vesselName string) ([]LiabilitySurveyor, error) {
	const q = `SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name
		FROM qnm.liability_surveyor WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySurveyorByVesselName: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySurveyor
	for rows.Next() {
		var r LiabilitySurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.LiabilityRef, &r.ApprovedFlag, &r.ReserveAmount, &r.SurveyorRef, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilitySurveyorWithinLimit3 re-rates liability surveyor for the nightly close.
func IsLiabilitySurveyorWithinLimit3(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinLimit4 allocates liability surveyor after the broker amends the slip.
func IsLiabilitySurveyorWithinLimit4(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinTolerance3 enriches liability surveyor after the broker amends the slip.
func IsLiabilitySurveyorWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindLiabilitySurveyorByLiabilityRef returns every liability surveyor matching the liability ref.
func (s *Store) FindLiabilitySurveyorByLiabilityRef(ctx context.Context, liabilityRef string) ([]LiabilitySurveyor, error) {
	const q = `SELECT surveyor_no, liability_ref, approved_flag, reserve_amount, surveyor_ref, vessel_name
		FROM qnm.liability_surveyor WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySurveyorByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySurveyor
	for rows.Next() {
		var r LiabilitySurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.LiabilityRef, &r.ApprovedFlag, &r.ReserveAmount, &r.SurveyorRef, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilitySurveyorWithinAppetite2 reverses liability surveyor for the monthly bordereau.
func IsLiabilitySurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinAuthority screens liability surveyor for sanction screening.
func IsLiabilitySurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilitySurveyorWithinLimit5 extracts liability surveyor after the broker amends the slip.
func IsLiabilitySurveyorWithinLimit5(amount float64, ceiling float64) bool {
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

