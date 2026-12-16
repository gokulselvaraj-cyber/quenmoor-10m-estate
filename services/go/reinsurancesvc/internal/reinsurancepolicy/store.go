// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancepolicy

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads reinsurance policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsurancePolicyByPolicyNo returns every reinsurance policy matching the policy no.
func (s *Store) FindReinsurancePolicyByPolicyNo(ctx context.Context, policyNo string) ([]ReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref
		FROM qnm.reinsurance_policy WHERE policy_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePolicy
	for rows.Next() {
		var r ReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.SurveyorRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePolicyBySurveyorRef returns every reinsurance policy matching the surveyor ref.
func (s *Store) FindReinsurancePolicyBySurveyorRef(ctx context.Context, surveyorRef string) ([]ReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref
		FROM qnm.reinsurance_policy WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePolicyBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePolicy
	for rows.Next() {
		var r ReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.SurveyorRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePolicyByGrossWeightKg returns every reinsurance policy matching the gross weight kg.
func (s *Store) FindReinsurancePolicyByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref
		FROM qnm.reinsurance_policy WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePolicyByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePolicy
	for rows.Next() {
		var r ReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.SurveyorRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePolicyBySurveyorRef2 returns every reinsurance policy matching the surveyor ref.
func (s *Store) FindReinsurancePolicyBySurveyorRef2(ctx context.Context, surveyorRef string) ([]ReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref
		FROM qnm.reinsurance_policy WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePolicyBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePolicy
	for rows.Next() {
		var r ReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.SurveyorRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePolicyBySettlementDate returns every reinsurance policy matching the settlement date.
func (s *Store) FindReinsurancePolicyBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref
		FROM qnm.reinsurance_policy WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePolicyBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePolicy
	for rows.Next() {
		var r ReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.SurveyorRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePolicyBySurveyorRef3 returns every reinsurance policy matching the surveyor ref.
func (s *Store) FindReinsurancePolicyBySurveyorRef3(ctx context.Context, surveyorRef string) ([]ReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref
		FROM qnm.reinsurance_policy WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePolicyBySurveyorRef3: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePolicy
	for rows.Next() {
		var r ReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.SurveyorRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePolicyByReserveAmount returns every reinsurance policy matching the reserve amount.
func (s *Store) FindReinsurancePolicyByReserveAmount(ctx context.Context, reserveAmount float64) ([]ReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref
		FROM qnm.reinsurance_policy WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePolicyByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePolicy
	for rows.Next() {
		var r ReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.SurveyorRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePolicyBySurveyorRef4 returns every reinsurance policy matching the surveyor ref.
func (s *Store) FindReinsurancePolicyBySurveyorRef4(ctx context.Context, surveyorRef string) ([]ReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref
		FROM qnm.reinsurance_policy WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePolicyBySurveyorRef4: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePolicy
	for rows.Next() {
		var r ReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.SurveyorRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePolicyByEffectiveDate returns every reinsurance policy matching the effective date.
func (s *Store) FindReinsurancePolicyByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, settlement_date, approved_flag, surveyor_ref, treaty_ref
		FROM qnm.reinsurance_policy WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePolicyByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePolicy
	for rows.Next() {
		var r ReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.SurveyorRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

