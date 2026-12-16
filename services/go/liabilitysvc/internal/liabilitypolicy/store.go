// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitypolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityPolicyByPolicyNo returns every liability policy matching the policy no.
func (s *Store) FindLiabilityPolicyByPolicyNo(ctx context.Context, policyNo string) ([]LiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, deductible_amount, surveyor_ref, currency_code, approved_flag
		FROM qnm.liability_policy WHERE policy_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPolicy
	for rows.Next() {
		var r LiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.DeductibleAmount, &r.SurveyorRef, &r.CurrencyCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityPolicyWithinAuthority3 screens liability policy for sanction screening.
func IsLiabilityPolicyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindLiabilityPolicyByCurrencyCode returns every liability policy matching the currency code.
func (s *Store) FindLiabilityPolicyByCurrencyCode(ctx context.Context, currencyCode string) ([]LiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, deductible_amount, surveyor_ref, currency_code, approved_flag
		FROM qnm.liability_policy WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPolicyByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPolicy
	for rows.Next() {
		var r LiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.DeductibleAmount, &r.SurveyorRef, &r.CurrencyCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityPolicyByCurrencyCode2 returns every liability policy matching the currency code.
func (s *Store) FindLiabilityPolicyByCurrencyCode2(ctx context.Context, currencyCode string) ([]LiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, deductible_amount, surveyor_ref, currency_code, approved_flag
		FROM qnm.liability_policy WHERE currency_code = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPolicyByCurrencyCode2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPolicy
	for rows.Next() {
		var r LiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.DeductibleAmount, &r.SurveyorRef, &r.CurrencyCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityPolicyWithinAppetite6 approves liability policy for the claims handler queue.
func IsLiabilityPolicyWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsLiabilityPolicyWithinAuthority4 recalculates liability policy for the claims handler queue.
func IsLiabilityPolicyWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindLiabilityPolicyByApprovedFlag returns every liability policy matching the approved flag.
func (s *Store) FindLiabilityPolicyByApprovedFlag(ctx context.Context, approvedFlag bool) ([]LiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, deductible_amount, surveyor_ref, currency_code, approved_flag
		FROM qnm.liability_policy WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPolicyByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPolicy
	for rows.Next() {
		var r LiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.DeductibleAmount, &r.SurveyorRef, &r.CurrencyCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityPolicyBySurveyorRef returns every liability policy matching the surveyor ref.
func (s *Store) FindLiabilityPolicyBySurveyorRef(ctx context.Context, surveyorRef string) ([]LiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, deductible_amount, surveyor_ref, currency_code, approved_flag
		FROM qnm.liability_policy WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPolicyBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPolicy
	for rows.Next() {
		var r LiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.DeductibleAmount, &r.SurveyorRef, &r.CurrencyCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityPolicyBySurveyorRef2 returns every liability policy matching the surveyor ref.
func (s *Store) FindLiabilityPolicyBySurveyorRef2(ctx context.Context, surveyorRef string) ([]LiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, deductible_amount, surveyor_ref, currency_code, approved_flag
		FROM qnm.liability_policy WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPolicyBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPolicy
	for rows.Next() {
		var r LiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.DeductibleAmount, &r.SurveyorRef, &r.CurrencyCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

