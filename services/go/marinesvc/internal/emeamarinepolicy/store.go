// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinepolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarinePolicyByPolicyNo returns every emea marine policy matching the policy no.
func (s *Store) FindEmeaMarinePolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaMarinePolicy, error) {
	const q = `SELECT policy_no, marine_ref, contact_email, country_code, priority, effective_date
		FROM qnm.emea_marine_policy WHERE policy_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePolicy
	for rows.Next() {
		var r EmeaMarinePolicy
		if err := rows.Scan(&r.PolicyNo, &r.MarineRef, &r.ContactEmail, &r.CountryCode, &r.Priority, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarinePolicyWithinLimit3 re-rates emea marine policy after the broker amends the slip.
func IsEmeaMarinePolicyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePolicyWithinTolerance5 archives emea marine policy for sanction screening.
func IsEmeaMarinePolicyWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaMarinePolicyByPerilCode returns every emea marine policy matching the peril code.
func (s *Store) FindEmeaMarinePolicyByPerilCode(ctx context.Context, perilCode string) ([]EmeaMarinePolicy, error) {
	const q = `SELECT policy_no, marine_ref, contact_email, country_code, priority, effective_date
		FROM qnm.emea_marine_policy WHERE peril_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePolicyByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePolicy
	for rows.Next() {
		var r EmeaMarinePolicy
		if err := rows.Scan(&r.PolicyNo, &r.MarineRef, &r.ContactEmail, &r.CountryCode, &r.Priority, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

