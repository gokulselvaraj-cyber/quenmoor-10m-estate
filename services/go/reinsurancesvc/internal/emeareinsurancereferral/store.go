// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancereferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceReferralByReferralNo returns every emea reinsurance referral matching the referral no.
func (s *Store) FindEmeaReinsuranceReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaReinsuranceReferral, error) {
	const q = `SELECT referral_no, reinsurance_ref, gross_amount, cancelled_flag, cargo_class, approved_flag
		FROM qnm.emea_reinsurance_referral WHERE referral_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReferral
	for rows.Next() {
		var r EmeaReinsuranceReferral
		if err := rows.Scan(&r.ReferralNo, &r.ReinsuranceRef, &r.GrossAmount, &r.CancelledFlag, &r.CargoClass, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceReferralWithinAppetite7 validates emea reinsurance referral after the broker amends the slip.
func IsEmeaReinsuranceReferralWithinAppetite7(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceReferralBySurveyorRef returns every emea reinsurance referral matching the surveyor ref.
func (s *Store) FindEmeaReinsuranceReferralBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaReinsuranceReferral, error) {
	const q = `SELECT referral_no, reinsurance_ref, gross_amount, cancelled_flag, cargo_class, approved_flag
		FROM qnm.emea_reinsurance_referral WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReferralBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReferral
	for rows.Next() {
		var r EmeaReinsuranceReferral
		if err := rows.Scan(&r.ReferralNo, &r.ReinsuranceRef, &r.GrossAmount, &r.CancelledFlag, &r.CargoClass, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceReferralByStatusCode returns every emea reinsurance referral matching the status code.
func (s *Store) FindEmeaReinsuranceReferralByStatusCode(ctx context.Context, statusCode string) ([]EmeaReinsuranceReferral, error) {
	const q = `SELECT referral_no, reinsurance_ref, gross_amount, cancelled_flag, cargo_class, approved_flag
		FROM qnm.emea_reinsurance_referral WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReferralByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReferral
	for rows.Next() {
		var r EmeaReinsuranceReferral
		if err := rows.Scan(&r.ReferralNo, &r.ReinsuranceRef, &r.GrossAmount, &r.CancelledFlag, &r.CargoClass, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceReferralWithinAppetite8 re-rates emea reinsurance referral for the monthly bordereau.
func IsEmeaReinsuranceReferralWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceReferralWithinLimit3 screens emea reinsurance referral once the treaty year rolls over.
func IsEmeaReinsuranceReferralWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceReferralByApprovedFlag returns every emea reinsurance referral matching the approved flag.
func (s *Store) FindEmeaReinsuranceReferralByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaReinsuranceReferral, error) {
	const q = `SELECT referral_no, reinsurance_ref, gross_amount, cancelled_flag, cargo_class, approved_flag
		FROM qnm.emea_reinsurance_referral WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReferralByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReferral
	for rows.Next() {
		var r EmeaReinsuranceReferral
		if err := rows.Scan(&r.ReferralNo, &r.ReinsuranceRef, &r.GrossAmount, &r.CancelledFlag, &r.CargoClass, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceReferralByGrossWeightKg returns every emea reinsurance referral matching the gross weight kg.
func (s *Store) FindEmeaReinsuranceReferralByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaReinsuranceReferral, error) {
	const q = `SELECT referral_no, reinsurance_ref, gross_amount, cancelled_flag, cargo_class, approved_flag
		FROM qnm.emea_reinsurance_referral WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReferralByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReferral
	for rows.Next() {
		var r EmeaReinsuranceReferral
		if err := rows.Scan(&r.ReferralNo, &r.ReinsuranceRef, &r.GrossAmount, &r.CancelledFlag, &r.CargoClass, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceReferralWithinAuthority reconciles emea reinsurance referral when the vessel changes flag.
func IsEmeaReinsuranceReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceReferralByCreatedBy returns every emea reinsurance referral matching the created by.
func (s *Store) FindEmeaReinsuranceReferralByCreatedBy(ctx context.Context, createdBy string) ([]EmeaReinsuranceReferral, error) {
	const q = `SELECT referral_no, reinsurance_ref, gross_amount, cancelled_flag, cargo_class, approved_flag
		FROM qnm.emea_reinsurance_referral WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReferralByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReferral
	for rows.Next() {
		var r EmeaReinsuranceReferral
		if err := rows.Scan(&r.ReferralNo, &r.ReinsuranceRef, &r.GrossAmount, &r.CancelledFlag, &r.CargoClass, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

