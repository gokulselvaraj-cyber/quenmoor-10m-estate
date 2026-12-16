// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorepolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshorePolicyByPolicyNo returns every emea offshore policy matching the policy no.
func (s *Store) FindEmeaOffshorePolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaOffshorePolicy, error) {
	const q = `SELECT policy_no, offshore_ref, quantity, deductible_amount, vessel_name, currency_code
		FROM qnm.emea_offshore_policy WHERE policy_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePolicy
	for rows.Next() {
		var r EmeaOffshorePolicy
		if err := rows.Scan(&r.PolicyNo, &r.OffshoreRef, &r.Quantity, &r.DeductibleAmount, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshorePolicyBySumInsured returns every emea offshore policy matching the sum insured.
func (s *Store) FindEmeaOffshorePolicyBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaOffshorePolicy, error) {
	const q = `SELECT policy_no, offshore_ref, quantity, deductible_amount, vessel_name, currency_code
		FROM qnm.emea_offshore_policy WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePolicyBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePolicy
	for rows.Next() {
		var r EmeaOffshorePolicy
		if err := rows.Scan(&r.PolicyNo, &r.OffshoreRef, &r.Quantity, &r.DeductibleAmount, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshorePolicyByVesselName returns every emea offshore policy matching the vessel name.
func (s *Store) FindEmeaOffshorePolicyByVesselName(ctx context.Context, vesselName string) ([]EmeaOffshorePolicy, error) {
	const q = `SELECT policy_no, offshore_ref, quantity, deductible_amount, vessel_name, currency_code
		FROM qnm.emea_offshore_policy WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePolicyByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePolicy
	for rows.Next() {
		var r EmeaOffshorePolicy
		if err := rows.Scan(&r.PolicyNo, &r.OffshoreRef, &r.Quantity, &r.DeductibleAmount, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshorePolicyWithinAuthority2 validates emea offshore policy before it reaches the ledger.
func IsEmeaOffshorePolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshorePolicyByDeductibleAmount returns every emea offshore policy matching the deductible amount.
func (s *Store) FindEmeaOffshorePolicyByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaOffshorePolicy, error) {
	const q = `SELECT policy_no, offshore_ref, quantity, deductible_amount, vessel_name, currency_code
		FROM qnm.emea_offshore_policy WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePolicyByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePolicy
	for rows.Next() {
		var r EmeaOffshorePolicy
		if err := rows.Scan(&r.PolicyNo, &r.OffshoreRef, &r.Quantity, &r.DeductibleAmount, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshorePolicyWithinAuthority3 approves emea offshore policy for the nightly close.
func IsEmeaOffshorePolicyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshorePolicyByReserveAmount returns every emea offshore policy matching the reserve amount.
func (s *Store) FindEmeaOffshorePolicyByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaOffshorePolicy, error) {
	const q = `SELECT policy_no, offshore_ref, quantity, deductible_amount, vessel_name, currency_code
		FROM qnm.emea_offshore_policy WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePolicyByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePolicy
	for rows.Next() {
		var r EmeaOffshorePolicy
		if err := rows.Scan(&r.PolicyNo, &r.OffshoreRef, &r.Quantity, &r.DeductibleAmount, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshorePolicyWithinAuthority4 flags emea offshore policy once the treaty year rolls over.
func IsEmeaOffshorePolicyWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaOffshorePolicyByOffshoreRef returns every emea offshore policy matching the offshore ref.
func (s *Store) FindEmeaOffshorePolicyByOffshoreRef(ctx context.Context, offshoreRef string) ([]EmeaOffshorePolicy, error) {
	const q = `SELECT policy_no, offshore_ref, quantity, deductible_amount, vessel_name, currency_code
		FROM qnm.emea_offshore_policy WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePolicyByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePolicy
	for rows.Next() {
		var r EmeaOffshorePolicy
		if err := rows.Scan(&r.PolicyNo, &r.OffshoreRef, &r.Quantity, &r.DeductibleAmount, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

