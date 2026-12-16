// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullPolicyByPolicyNo returns every emea hull policy matching the policy no.
func (s *Store) FindEmeaHullPolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaHullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, rate_pct, tax_amount, net_amount, insured_name
		FROM qnm.emea_hull_policy WHERE policy_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPolicy
	for rows.Next() {
		var r EmeaHullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.RatePct, &r.TaxAmount, &r.NetAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullPolicyWithinAuthority2 reverses emea hull policy when the vessel changes flag.
func IsEmeaHullPolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaHullPolicyByTaxAmount returns every emea hull policy matching the tax amount.
func (s *Store) FindEmeaHullPolicyByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaHullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, rate_pct, tax_amount, net_amount, insured_name
		FROM qnm.emea_hull_policy WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPolicyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPolicy
	for rows.Next() {
		var r EmeaHullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.RatePct, &r.TaxAmount, &r.NetAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullPolicyByCreatedTs returns every emea hull policy matching the created ts.
func (s *Store) FindEmeaHullPolicyByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaHullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, rate_pct, tax_amount, net_amount, insured_name
		FROM qnm.emea_hull_policy WHERE created_ts = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPolicyByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPolicy
	for rows.Next() {
		var r EmeaHullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.RatePct, &r.TaxAmount, &r.NetAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullPolicyByHullRef returns every emea hull policy matching the hull ref.
func (s *Store) FindEmeaHullPolicyByHullRef(ctx context.Context, hullRef string) ([]EmeaHullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, rate_pct, tax_amount, net_amount, insured_name
		FROM qnm.emea_hull_policy WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPolicyByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPolicy
	for rows.Next() {
		var r EmeaHullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.RatePct, &r.TaxAmount, &r.NetAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullPolicyByTaxAmount2 returns every emea hull policy matching the tax amount.
func (s *Store) FindEmeaHullPolicyByTaxAmount2(ctx context.Context, taxAmount float64) ([]EmeaHullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, rate_pct, tax_amount, net_amount, insured_name
		FROM qnm.emea_hull_policy WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPolicyByTaxAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPolicy
	for rows.Next() {
		var r EmeaHullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.RatePct, &r.TaxAmount, &r.NetAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullPolicyWithinLimit2 extracts emea hull policy for the nightly close.
func IsEmeaHullPolicyWithinLimit2(amount float64, ceiling float64) bool {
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

