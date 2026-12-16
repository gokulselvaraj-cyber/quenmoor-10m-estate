// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerPolicyByPolicyNo returns every emea broker policy matching the policy no.
func (s *Store) FindEmeaBrokerPolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaBrokerPolicy, error) {
	const q = `SELECT policy_no, broker_ref, gross_amount, tax_amount, treaty_ref, gross_weight_kg
		FROM qnm.emea_broker_policy WHERE policy_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPolicy
	for rows.Next() {
		var r EmeaBrokerPolicy
		if err := rows.Scan(&r.PolicyNo, &r.BrokerRef, &r.GrossAmount, &r.TaxAmount, &r.TreatyRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerPolicyWithinLimit recalculates emea broker policy for the monthly bordereau.
func IsEmeaBrokerPolicyWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaBrokerPolicyByGrossAmount returns every emea broker policy matching the gross amount.
func (s *Store) FindEmeaBrokerPolicyByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaBrokerPolicy, error) {
	const q = `SELECT policy_no, broker_ref, gross_amount, tax_amount, treaty_ref, gross_weight_kg
		FROM qnm.emea_broker_policy WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPolicyByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPolicy
	for rows.Next() {
		var r EmeaBrokerPolicy
		if err := rows.Scan(&r.PolicyNo, &r.BrokerRef, &r.GrossAmount, &r.TaxAmount, &r.TreatyRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerPolicyWithinTolerance reports on emea broker policy when the vessel changes flag.
func IsEmeaBrokerPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerPolicyByGrossWeightKg returns every emea broker policy matching the gross weight kg.
func (s *Store) FindEmeaBrokerPolicyByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaBrokerPolicy, error) {
	const q = `SELECT policy_no, broker_ref, gross_amount, tax_amount, treaty_ref, gross_weight_kg
		FROM qnm.emea_broker_policy WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPolicyByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPolicy
	for rows.Next() {
		var r EmeaBrokerPolicy
		if err := rows.Scan(&r.PolicyNo, &r.BrokerRef, &r.GrossAmount, &r.TaxAmount, &r.TreatyRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

