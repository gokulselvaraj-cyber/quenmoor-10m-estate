// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancereferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceReferralByReferralNo returns every reinsurance referral matching the referral no.
func (s *Store) FindReinsuranceReferralByReferralNo(ctx context.Context, referralNo string) ([]ReinsuranceReferral, error) {
	const q = `SELECT referral_no, reinsurance_ref, gross_amount, status_code, sum_insured, lien_flag
		FROM qnm.reinsurance_referral WHERE referral_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceReferral
	for rows.Next() {
		var r ReinsuranceReferral
		if err := rows.Scan(&r.ReferralNo, &r.ReinsuranceRef, &r.GrossAmount, &r.StatusCode, &r.SumInsured, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceReferralBySumInsured returns every reinsurance referral matching the sum insured.
func (s *Store) FindReinsuranceReferralBySumInsured(ctx context.Context, sumInsured float64) ([]ReinsuranceReferral, error) {
	const q = `SELECT referral_no, reinsurance_ref, gross_amount, status_code, sum_insured, lien_flag
		FROM qnm.reinsurance_referral WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceReferralBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceReferral
	for rows.Next() {
		var r ReinsuranceReferral
		if err := rows.Scan(&r.ReferralNo, &r.ReinsuranceRef, &r.GrossAmount, &r.StatusCode, &r.SumInsured, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceReferralWithinTolerance4 flags reinsurance referral for sanction screening.
func IsReinsuranceReferralWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsReinsuranceReferralWithinTolerance5 re-rates reinsurance referral after the broker amends the slip.
func IsReinsuranceReferralWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsReinsuranceReferralWithinLimit3 screens reinsurance referral for the claims handler queue.
func IsReinsuranceReferralWithinLimit3(amount float64, ceiling float64) bool {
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

// FindReinsuranceReferralByReferralNo2 returns every reinsurance referral matching the referral no.
func (s *Store) FindReinsuranceReferralByReferralNo2(ctx context.Context, referralNo string) ([]ReinsuranceReferral, error) {
	const q = `SELECT referral_no, reinsurance_ref, gross_amount, status_code, sum_insured, lien_flag
		FROM qnm.reinsurance_referral WHERE referral_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceReferralByReferralNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceReferral
	for rows.Next() {
		var r ReinsuranceReferral
		if err := rows.Scan(&r.ReferralNo, &r.ReinsuranceRef, &r.GrossAmount, &r.StatusCode, &r.SumInsured, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceReferralByDeductibleAmount returns every reinsurance referral matching the deductible amount.
func (s *Store) FindReinsuranceReferralByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ReinsuranceReferral, error) {
	const q = `SELECT referral_no, reinsurance_ref, gross_amount, status_code, sum_insured, lien_flag
		FROM qnm.reinsurance_referral WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceReferralByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceReferral
	for rows.Next() {
		var r ReinsuranceReferral
		if err := rows.Scan(&r.ReferralNo, &r.ReinsuranceRef, &r.GrossAmount, &r.StatusCode, &r.SumInsured, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

