// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectPolicyByPolicyNo returns every project policy matching the policy no.
func (s *Store) FindProjectPolicyByPolicyNo(ctx context.Context, policyNo string) ([]ProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, effective_date, insured_name, port_of_loading, quantity
		FROM qnm.project_policy WHERE policy_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectPolicy
	for rows.Next() {
		var r ProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.EffectiveDate, &r.InsuredName, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectPolicyByRatePct returns every project policy matching the rate pct.
func (s *Store) FindProjectPolicyByRatePct(ctx context.Context, ratePct float64) ([]ProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, effective_date, insured_name, port_of_loading, quantity
		FROM qnm.project_policy WHERE rate_pct = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPolicyByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ProjectPolicy
	for rows.Next() {
		var r ProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.EffectiveDate, &r.InsuredName, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectPolicyByGrossWeightKg returns every project policy matching the gross weight kg.
func (s *Store) FindProjectPolicyByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, effective_date, insured_name, port_of_loading, quantity
		FROM qnm.project_policy WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPolicyByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ProjectPolicy
	for rows.Next() {
		var r ProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.EffectiveDate, &r.InsuredName, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectPolicyByInsuredName returns every project policy matching the insured name.
func (s *Store) FindProjectPolicyByInsuredName(ctx context.Context, insuredName string) ([]ProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, effective_date, insured_name, port_of_loading, quantity
		FROM qnm.project_policy WHERE insured_name = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPolicyByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ProjectPolicy
	for rows.Next() {
		var r ProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.EffectiveDate, &r.InsuredName, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectPolicyWithinLimit reports on project policy so finance can reconcile.
func IsProjectPolicyWithinLimit(amount float64, ceiling float64) bool {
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

// FindProjectPolicyByEffectiveDate returns every project policy matching the effective date.
func (s *Store) FindProjectPolicyByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, effective_date, insured_name, port_of_loading, quantity
		FROM qnm.project_policy WHERE effective_date = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPolicyByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ProjectPolicy
	for rows.Next() {
		var r ProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.EffectiveDate, &r.InsuredName, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectPolicyWithinTolerance loads project policy for the claims handler queue.
func IsProjectPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectPolicyWithinLimit2 allocates project policy once the treaty year rolls over.
func IsProjectPolicyWithinLimit2(amount float64, ceiling float64) bool {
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

