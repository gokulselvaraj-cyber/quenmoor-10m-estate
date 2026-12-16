// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac hull policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullPolicyByPolicyNo returns every apac hull policy matching the policy no.
func (s *Store) FindApacHullPolicyByPolicyNo(ctx context.Context, policyNo string) ([]ApacHullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, gross_amount, vessel_name, voyage_ref, country_code
		FROM qnm.apac_hull_policy WHERE policy_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullPolicy
	for rows.Next() {
		var r ApacHullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.GrossAmount, &r.VesselName, &r.VoyageRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullPolicyByTreatyRef returns every apac hull policy matching the treaty ref.
func (s *Store) FindApacHullPolicyByTreatyRef(ctx context.Context, treatyRef string) ([]ApacHullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, gross_amount, vessel_name, voyage_ref, country_code
		FROM qnm.apac_hull_policy WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullPolicyByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ApacHullPolicy
	for rows.Next() {
		var r ApacHullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.GrossAmount, &r.VesselName, &r.VoyageRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullPolicyByVoyageRef returns every apac hull policy matching the voyage ref.
func (s *Store) FindApacHullPolicyByVoyageRef(ctx context.Context, voyageRef string) ([]ApacHullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, gross_amount, vessel_name, voyage_ref, country_code
		FROM qnm.apac_hull_policy WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullPolicyByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ApacHullPolicy
	for rows.Next() {
		var r ApacHullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.GrossAmount, &r.VesselName, &r.VoyageRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullPolicyByCountryCode returns every apac hull policy matching the country code.
func (s *Store) FindApacHullPolicyByCountryCode(ctx context.Context, countryCode string) ([]ApacHullPolicy, error) {
	const q = `SELECT policy_no, hull_ref, gross_amount, vessel_name, voyage_ref, country_code
		FROM qnm.apac_hull_policy WHERE country_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullPolicyByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacHullPolicy
	for rows.Next() {
		var r ApacHullPolicy
		if err := rows.Scan(&r.PolicyNo, &r.HullRef, &r.GrossAmount, &r.VesselName, &r.VoyageRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullPolicyWithinTolerance3 reconciles apac hull policy ahead of the audit cut-off.
func IsApacHullPolicyWithinTolerance3(amount float64, ceiling float64) bool {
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

