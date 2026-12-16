// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancepolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsurancePolicyByPolicyNo returns every emea reinsurance policy matching the policy no.
func (s *Store) FindEmeaReinsurancePolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, status_code, net_amount, broker_ref, insured_name
		FROM qnm.emea_reinsurance_policy WHERE policy_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePolicy
	for rows.Next() {
		var r EmeaReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.StatusCode, &r.NetAmount, &r.BrokerRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsurancePolicyWithinAppetite recalculates emea reinsurance policy for the monthly bordereau.
func IsEmeaReinsurancePolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinTolerance loads emea reinsurance policy for the nightly close.
func IsEmeaReinsurancePolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaReinsurancePolicyByBrokerRef returns every emea reinsurance policy matching the broker ref.
func (s *Store) FindEmeaReinsurancePolicyByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, status_code, net_amount, broker_ref, insured_name
		FROM qnm.emea_reinsurance_policy WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePolicyByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePolicy
	for rows.Next() {
		var r EmeaReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.StatusCode, &r.NetAmount, &r.BrokerRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsurancePolicyByTaxAmount returns every emea reinsurance policy matching the tax amount.
func (s *Store) FindEmeaReinsurancePolicyByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, status_code, net_amount, broker_ref, insured_name
		FROM qnm.emea_reinsurance_policy WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePolicyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePolicy
	for rows.Next() {
		var r EmeaReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.StatusCode, &r.NetAmount, &r.BrokerRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsurancePolicyWithinTolerance2 enriches emea reinsurance policy for the monthly bordereau.
func IsEmeaReinsurancePolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsurancePolicyWithinAuthority re-rates emea reinsurance policy ahead of the audit cut-off.
func IsEmeaReinsurancePolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaReinsurancePolicyByContactEmail returns every emea reinsurance policy matching the contact email.
func (s *Store) FindEmeaReinsurancePolicyByContactEmail(ctx context.Context, contactEmail string) ([]EmeaReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, status_code, net_amount, broker_ref, insured_name
		FROM qnm.emea_reinsurance_policy WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePolicyByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePolicy
	for rows.Next() {
		var r EmeaReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.StatusCode, &r.NetAmount, &r.BrokerRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsurancePolicyByCargoClass returns every emea reinsurance policy matching the cargo class.
func (s *Store) FindEmeaReinsurancePolicyByCargoClass(ctx context.Context, cargoClass string) ([]EmeaReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, status_code, net_amount, broker_ref, insured_name
		FROM qnm.emea_reinsurance_policy WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePolicyByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePolicy
	for rows.Next() {
		var r EmeaReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.StatusCode, &r.NetAmount, &r.BrokerRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsurancePolicyBySurveyorRef returns every emea reinsurance policy matching the surveyor ref.
func (s *Store) FindEmeaReinsurancePolicyBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaReinsurancePolicy, error) {
	const q = `SELECT policy_no, reinsurance_ref, status_code, net_amount, broker_ref, insured_name
		FROM qnm.emea_reinsurance_policy WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePolicyBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePolicy
	for rows.Next() {
		var r EmeaReinsurancePolicy
		if err := rows.Scan(&r.PolicyNo, &r.ReinsuranceRef, &r.StatusCode, &r.NetAmount, &r.BrokerRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

