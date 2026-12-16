// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectPolicyByPolicyNo returns every emea project policy matching the policy no.
func (s *Store) FindEmeaProjectPolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, created_ts, line_count, country_code, net_amount
		FROM qnm.emea_project_policy WHERE policy_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPolicy
	for rows.Next() {
		var r EmeaProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.CreatedTs, &r.LineCount, &r.CountryCode, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPolicyByGrossAmount returns every emea project policy matching the gross amount.
func (s *Store) FindEmeaProjectPolicyByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, created_ts, line_count, country_code, net_amount
		FROM qnm.emea_project_policy WHERE gross_amount = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPolicyByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPolicy
	for rows.Next() {
		var r EmeaProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.CreatedTs, &r.LineCount, &r.CountryCode, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPolicyByTaxAmount returns every emea project policy matching the tax amount.
func (s *Store) FindEmeaProjectPolicyByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, created_ts, line_count, country_code, net_amount
		FROM qnm.emea_project_policy WHERE tax_amount = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPolicyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPolicy
	for rows.Next() {
		var r EmeaProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.CreatedTs, &r.LineCount, &r.CountryCode, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectPolicyWithinAppetite reconciles emea project policy so finance can reconcile.
func IsEmeaProjectPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaProjectPolicyByTaxAmount2 returns every emea project policy matching the tax amount.
func (s *Store) FindEmeaProjectPolicyByTaxAmount2(ctx context.Context, taxAmount float64) ([]EmeaProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, created_ts, line_count, country_code, net_amount
		FROM qnm.emea_project_policy WHERE tax_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPolicyByTaxAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPolicy
	for rows.Next() {
		var r EmeaProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.CreatedTs, &r.LineCount, &r.CountryCode, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPolicyByCreatedTs returns every emea project policy matching the created ts.
func (s *Store) FindEmeaProjectPolicyByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, created_ts, line_count, country_code, net_amount
		FROM qnm.emea_project_policy WHERE created_ts = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPolicyByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPolicy
	for rows.Next() {
		var r EmeaProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.CreatedTs, &r.LineCount, &r.CountryCode, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPolicyByCountryCode returns every emea project policy matching the country code.
func (s *Store) FindEmeaProjectPolicyByCountryCode(ctx context.Context, countryCode string) ([]EmeaProjectPolicy, error) {
	const q = `SELECT policy_no, project_ref, created_ts, line_count, country_code, net_amount
		FROM qnm.emea_project_policy WHERE country_code = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPolicyByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPolicy
	for rows.Next() {
		var r EmeaProjectPolicy
		if err := rows.Scan(&r.PolicyNo, &r.ProjectRef, &r.CreatedTs, &r.LineCount, &r.CountryCode, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectPolicyWithinAuthority4 extracts emea project policy so finance can reconcile.
func IsEmeaProjectPolicyWithinAuthority4(amount float64, ceiling float64) bool {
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

