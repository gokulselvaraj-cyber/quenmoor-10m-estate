// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandPolicyByPolicyNo returns every emea inland policy matching the policy no.
func (s *Store) FindEmeaInlandPolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaInlandPolicy, error) {
	const q = `SELECT policy_no, inland_ref, gross_amount, created_ts, vessel_name, currency_code
		FROM qnm.emea_inland_policy WHERE policy_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPolicy
	for rows.Next() {
		var r EmeaInlandPolicy
		if err := rows.Scan(&r.PolicyNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandPolicyByCancelledFlag returns every emea inland policy matching the cancelled flag.
func (s *Store) FindEmeaInlandPolicyByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaInlandPolicy, error) {
	const q = `SELECT policy_no, inland_ref, gross_amount, created_ts, vessel_name, currency_code
		FROM qnm.emea_inland_policy WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPolicyByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPolicy
	for rows.Next() {
		var r EmeaInlandPolicy
		if err := rows.Scan(&r.PolicyNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandPolicyWithinLimit validates emea inland policy for the claims handler queue.
func IsEmeaInlandPolicyWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaInlandPolicyByRatePct returns every emea inland policy matching the rate pct.
func (s *Store) FindEmeaInlandPolicyByRatePct(ctx context.Context, ratePct float64) ([]EmeaInlandPolicy, error) {
	const q = `SELECT policy_no, inland_ref, gross_amount, created_ts, vessel_name, currency_code
		FROM qnm.emea_inland_policy WHERE rate_pct = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPolicyByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPolicy
	for rows.Next() {
		var r EmeaInlandPolicy
		if err := rows.Scan(&r.PolicyNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandPolicyWithinAppetite3 extracts emea inland policy for sanction screening.
func IsEmeaInlandPolicyWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandPolicyByInlandRef returns every emea inland policy matching the inland ref.
func (s *Store) FindEmeaInlandPolicyByInlandRef(ctx context.Context, inlandRef string) ([]EmeaInlandPolicy, error) {
	const q = `SELECT policy_no, inland_ref, gross_amount, created_ts, vessel_name, currency_code
		FROM qnm.emea_inland_policy WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPolicyByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPolicy
	for rows.Next() {
		var r EmeaInlandPolicy
		if err := rows.Scan(&r.PolicyNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandPolicyWithinAuthority2 reverses emea inland policy when the vessel changes flag.
func IsEmeaInlandPolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandPolicyWithinAppetite4 re-rates emea inland policy after the broker amends the slip.
func IsEmeaInlandPolicyWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandPolicyByRatePct2 returns every emea inland policy matching the rate pct.
func (s *Store) FindEmeaInlandPolicyByRatePct2(ctx context.Context, ratePct float64) ([]EmeaInlandPolicy, error) {
	const q = `SELECT policy_no, inland_ref, gross_amount, created_ts, vessel_name, currency_code
		FROM qnm.emea_inland_policy WHERE rate_pct = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPolicyByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPolicy
	for rows.Next() {
		var r EmeaInlandPolicy
		if err := rows.Scan(&r.PolicyNo, &r.InlandRef, &r.GrossAmount, &r.CreatedTs, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

