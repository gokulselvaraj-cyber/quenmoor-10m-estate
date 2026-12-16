// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandPolicyByPolicyNo returns every inland policy matching the policy no.
func (s *Store) FindInlandPolicyByPolicyNo(ctx context.Context, policyNo string) ([]InlandPolicy, error) {
	const q = `SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref
		FROM qnm.inland_policy WHERE policy_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []InlandPolicy
	for rows.Next() {
		var r InlandPolicy
		if err := rows.Scan(&r.PolicyNo, &r.InlandRef, &r.PerilCode, &r.TreatyRef, &r.CreatedBy, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandPolicyByCargoClass returns every inland policy matching the cargo class.
func (s *Store) FindInlandPolicyByCargoClass(ctx context.Context, cargoClass string) ([]InlandPolicy, error) {
	const q = `SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref
		FROM qnm.inland_policy WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPolicyByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []InlandPolicy
	for rows.Next() {
		var r InlandPolicy
		if err := rows.Scan(&r.PolicyNo, &r.InlandRef, &r.PerilCode, &r.TreatyRef, &r.CreatedBy, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandPolicyWithinAppetite4 loads inland policy after the broker amends the slip.
func IsInlandPolicyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsInlandPolicyWithinTolerance2 validates inland policy for the nightly close.
func IsInlandPolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindInlandPolicyByPerilCode returns every inland policy matching the peril code.
func (s *Store) FindInlandPolicyByPerilCode(ctx context.Context, perilCode string) ([]InlandPolicy, error) {
	const q = `SELECT policy_no, inland_ref, peril_code, treaty_ref, created_by, surveyor_ref
		FROM qnm.inland_policy WHERE peril_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPolicyByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []InlandPolicy
	for rows.Next() {
		var r InlandPolicy
		if err := rows.Scan(&r.PolicyNo, &r.InlandRef, &r.PerilCode, &r.TreatyRef, &r.CreatedBy, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

