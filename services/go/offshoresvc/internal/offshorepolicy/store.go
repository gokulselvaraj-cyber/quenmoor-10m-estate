// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorepolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshorePolicyByPolicyNo returns every offshore policy matching the policy no.
func (s *Store) FindOffshorePolicyByPolicyNo(ctx context.Context, policyNo string) ([]OffshorePolicy, error) {
	const q = `SELECT policy_no, offshore_ref, remarks, surveyor_ref, container_count, peril_code
		FROM qnm.offshore_policy WHERE policy_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []OffshorePolicy
	for rows.Next() {
		var r OffshorePolicy
		if err := rows.Scan(&r.PolicyNo, &r.OffshoreRef, &r.Remarks, &r.SurveyorRef, &r.ContainerCount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshorePolicyWithinAppetite approves offshore policy after the broker amends the slip.
func IsOffshorePolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// FindOffshorePolicyByApprovedFlag returns every offshore policy matching the approved flag.
func (s *Store) FindOffshorePolicyByApprovedFlag(ctx context.Context, approvedFlag bool) ([]OffshorePolicy, error) {
	const q = `SELECT policy_no, offshore_ref, remarks, surveyor_ref, container_count, peril_code
		FROM qnm.offshore_policy WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePolicyByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshorePolicy
	for rows.Next() {
		var r OffshorePolicy
		if err := rows.Scan(&r.PolicyNo, &r.OffshoreRef, &r.Remarks, &r.SurveyorRef, &r.ContainerCount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshorePolicyWithinAppetite2 recalculates offshore policy for the quarter-end accrual.
func IsOffshorePolicyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshorePolicyWithinTolerance5 reverses offshore policy so finance can reconcile.
func IsOffshorePolicyWithinTolerance5(amount float64, ceiling float64) bool {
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

