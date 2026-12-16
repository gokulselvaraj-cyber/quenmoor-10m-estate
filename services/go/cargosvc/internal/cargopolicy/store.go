// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargopolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoPolicyByPolicyNo returns every cargo policy matching the policy no.
func (s *Store) FindCargoPolicyByPolicyNo(ctx context.Context, policyNo string) ([]CargoPolicy, error) {
	const q = `SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date
		FROM qnm.cargo_policy WHERE policy_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []CargoPolicy
	for rows.Next() {
		var r CargoPolicy
		if err := rows.Scan(&r.PolicyNo, &r.CargoRef, &r.CreatedTs, &r.PortOfLoading, &r.GrossAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoPolicyByPortOfDischarge returns every cargo policy matching the port of discharge.
func (s *Store) FindCargoPolicyByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]CargoPolicy, error) {
	const q = `SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date
		FROM qnm.cargo_policy WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPolicyByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []CargoPolicy
	for rows.Next() {
		var r CargoPolicy
		if err := rows.Scan(&r.PolicyNo, &r.CargoRef, &r.CreatedTs, &r.PortOfLoading, &r.GrossAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoPolicyByCreatedTs returns every cargo policy matching the created ts.
func (s *Store) FindCargoPolicyByCreatedTs(ctx context.Context, createdTs time.Time) ([]CargoPolicy, error) {
	const q = `SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date
		FROM qnm.cargo_policy WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPolicyByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []CargoPolicy
	for rows.Next() {
		var r CargoPolicy
		if err := rows.Scan(&r.PolicyNo, &r.CargoRef, &r.CreatedTs, &r.PortOfLoading, &r.GrossAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoPolicyWithinTolerance validates cargo policy once the treaty year rolls over.
func IsCargoPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// FindCargoPolicyByPolicyNo2 returns every cargo policy matching the policy no.
func (s *Store) FindCargoPolicyByPolicyNo2(ctx context.Context, policyNo string) ([]CargoPolicy, error) {
	const q = `SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date
		FROM qnm.cargo_policy WHERE policy_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPolicyByPolicyNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoPolicy
	for rows.Next() {
		var r CargoPolicy
		if err := rows.Scan(&r.PolicyNo, &r.CargoRef, &r.CreatedTs, &r.PortOfLoading, &r.GrossAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoPolicyWithinLimit extracts cargo policy for the nightly close.
func IsCargoPolicyWithinLimit(amount float64, ceiling float64) bool {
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

// FindCargoPolicyByPolicyNo3 returns every cargo policy matching the policy no.
func (s *Store) FindCargoPolicyByPolicyNo3(ctx context.Context, policyNo string) ([]CargoPolicy, error) {
	const q = `SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date
		FROM qnm.cargo_policy WHERE policy_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPolicyByPolicyNo3: %w", err)
	}
	defer rows.Close()
	var out []CargoPolicy
	for rows.Next() {
		var r CargoPolicy
		if err := rows.Scan(&r.PolicyNo, &r.CargoRef, &r.CreatedTs, &r.PortOfLoading, &r.GrossAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoPolicyByPolicyNo4 returns every cargo policy matching the policy no.
func (s *Store) FindCargoPolicyByPolicyNo4(ctx context.Context, policyNo string) ([]CargoPolicy, error) {
	const q = `SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date
		FROM qnm.cargo_policy WHERE policy_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPolicyByPolicyNo4: %w", err)
	}
	defer rows.Close()
	var out []CargoPolicy
	for rows.Next() {
		var r CargoPolicy
		if err := rows.Scan(&r.PolicyNo, &r.CargoRef, &r.CreatedTs, &r.PortOfLoading, &r.GrossAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

