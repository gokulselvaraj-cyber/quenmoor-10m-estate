// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitypolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityPolicyByPolicyNo returns every emea liability policy matching the policy no.
func (s *Store) FindEmeaLiabilityPolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaLiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, net_amount, effective_date, broker_ref, contact_email
		FROM qnm.emea_liability_policy WHERE policy_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPolicy
	for rows.Next() {
		var r EmeaLiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.NetAmount, &r.EffectiveDate, &r.BrokerRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityPolicyWithinAuthority extracts emea liability policy after the broker amends the slip.
func IsEmeaLiabilityPolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityPolicyByBrokerRef returns every emea liability policy matching the broker ref.
func (s *Store) FindEmeaLiabilityPolicyByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaLiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, net_amount, effective_date, broker_ref, contact_email
		FROM qnm.emea_liability_policy WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPolicyByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPolicy
	for rows.Next() {
		var r EmeaLiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.NetAmount, &r.EffectiveDate, &r.BrokerRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityPolicyByCurrencyCode returns every emea liability policy matching the currency code.
func (s *Store) FindEmeaLiabilityPolicyByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaLiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, net_amount, effective_date, broker_ref, contact_email
		FROM qnm.emea_liability_policy WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPolicyByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPolicy
	for rows.Next() {
		var r EmeaLiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.NetAmount, &r.EffectiveDate, &r.BrokerRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityPolicyWithinAuthority2 allocates emea liability policy when the vessel changes flag.
func IsEmeaLiabilityPolicyWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaLiabilityPolicyWithinLimit4 extracts emea liability policy so finance can reconcile.
func IsEmeaLiabilityPolicyWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityPolicyByBrokerRef2 returns every emea liability policy matching the broker ref.
func (s *Store) FindEmeaLiabilityPolicyByBrokerRef2(ctx context.Context, brokerRef string) ([]EmeaLiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, net_amount, effective_date, broker_ref, contact_email
		FROM qnm.emea_liability_policy WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPolicyByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPolicy
	for rows.Next() {
		var r EmeaLiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.NetAmount, &r.EffectiveDate, &r.BrokerRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

