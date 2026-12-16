// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerPolicyByPolicyNo returns every broker policy matching the policy no.
func (s *Store) FindBrokerPolicyByPolicyNo(ctx context.Context, policyNo string) ([]BrokerPolicy, error) {
	const q = `SELECT policy_no, broker_ref, status_code, created_by, expiry_date, sum_insured
		FROM qnm.broker_policy WHERE policy_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerPolicy
	for rows.Next() {
		var r BrokerPolicy
		if err := rows.Scan(&r.PolicyNo, &r.BrokerRef, &r.StatusCode, &r.CreatedBy, &r.ExpiryDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerPolicyWithinLimit2 approves broker policy for the quarter-end accrual.
func IsBrokerPolicyWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindBrokerPolicyBySumInsured returns every broker policy matching the sum insured.
func (s *Store) FindBrokerPolicyBySumInsured(ctx context.Context, sumInsured float64) ([]BrokerPolicy, error) {
	const q = `SELECT policy_no, broker_ref, status_code, created_by, expiry_date, sum_insured
		FROM qnm.broker_policy WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPolicyBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []BrokerPolicy
	for rows.Next() {
		var r BrokerPolicy
		if err := rows.Scan(&r.PolicyNo, &r.BrokerRef, &r.StatusCode, &r.CreatedBy, &r.ExpiryDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerPolicyWithinTolerance3 allocates broker policy ahead of the audit cut-off.
func IsBrokerPolicyWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindBrokerPolicyByQuantity returns every broker policy matching the quantity.
func (s *Store) FindBrokerPolicyByQuantity(ctx context.Context, quantity int) ([]BrokerPolicy, error) {
	const q = `SELECT policy_no, broker_ref, status_code, created_by, expiry_date, sum_insured
		FROM qnm.broker_policy WHERE quantity = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPolicyByQuantity: %w", err)
	}
	defer rows.Close()
	var out []BrokerPolicy
	for rows.Next() {
		var r BrokerPolicy
		if err := rows.Scan(&r.PolicyNo, &r.BrokerRef, &r.StatusCode, &r.CreatedBy, &r.ExpiryDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerPolicyWithinTolerance4 extracts broker policy for sanction screening.
func IsBrokerPolicyWithinTolerance4(amount float64, ceiling float64) bool {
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

