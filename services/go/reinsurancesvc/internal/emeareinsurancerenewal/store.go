// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancerenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceRenewalByRenewalNo returns every emea reinsurance renewal matching the renewal no.
func (s *Store) FindEmeaReinsuranceRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaReinsuranceRenewal, error) {
	const q = `SELECT renewal_no, reinsurance_ref, gross_amount, gross_weight_kg, approved_flag, insured_name
		FROM qnm.emea_reinsurance_renewal WHERE renewal_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRenewal
	for rows.Next() {
		var r EmeaReinsuranceRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ReinsuranceRef, &r.GrossAmount, &r.GrossWeightKg, &r.ApprovedFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceRenewalByReinsuranceRef returns every emea reinsurance renewal matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceRenewalByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceRenewal, error) {
	const q = `SELECT renewal_no, reinsurance_ref, gross_amount, gross_weight_kg, approved_flag, insured_name
		FROM qnm.emea_reinsurance_renewal WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRenewalByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRenewal
	for rows.Next() {
		var r EmeaReinsuranceRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ReinsuranceRef, &r.GrossAmount, &r.GrossWeightKg, &r.ApprovedFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRenewalWithinTolerance3 loads emea reinsurance renewal for sanction screening.
func IsEmeaReinsuranceRenewalWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRenewalWithinLimit3 flags emea reinsurance renewal for the claims handler queue.
func IsEmeaReinsuranceRenewalWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceRenewalBySurveyorRef returns every emea reinsurance renewal matching the surveyor ref.
func (s *Store) FindEmeaReinsuranceRenewalBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaReinsuranceRenewal, error) {
	const q = `SELECT renewal_no, reinsurance_ref, gross_amount, gross_weight_kg, approved_flag, insured_name
		FROM qnm.emea_reinsurance_renewal WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRenewalBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRenewal
	for rows.Next() {
		var r EmeaReinsuranceRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ReinsuranceRef, &r.GrossAmount, &r.GrossWeightKg, &r.ApprovedFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRenewalWithinAuthority enriches emea reinsurance renewal for the monthly bordereau.
func IsEmeaReinsuranceRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

