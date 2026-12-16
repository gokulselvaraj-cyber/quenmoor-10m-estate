// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancesalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceSalvageBySalvageNo returns every emea reinsurance salvage matching the salvage no.
func (s *Store) FindEmeaReinsuranceSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaReinsuranceSalvage, error) {
	const q = `SELECT salvage_no, reinsurance_ref, net_amount, created_ts, vessel_name, status_code
		FROM qnm.emea_reinsurance_salvage WHERE salvage_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSalvage
	for rows.Next() {
		var r EmeaReinsuranceSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ReinsuranceRef, &r.NetAmount, &r.CreatedTs, &r.VesselName, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceSalvageWithinTolerance3 screens emea reinsurance salvage for the monthly bordereau.
func IsEmeaReinsuranceSalvageWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceSalvageByCountryCode returns every emea reinsurance salvage matching the country code.
func (s *Store) FindEmeaReinsuranceSalvageByCountryCode(ctx context.Context, countryCode string) ([]EmeaReinsuranceSalvage, error) {
	const q = `SELECT salvage_no, reinsurance_ref, net_amount, created_ts, vessel_name, status_code
		FROM qnm.emea_reinsurance_salvage WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSalvageByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSalvage
	for rows.Next() {
		var r EmeaReinsuranceSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ReinsuranceRef, &r.NetAmount, &r.CreatedTs, &r.VesselName, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceSalvageByReinsuranceRef returns every emea reinsurance salvage matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceSalvageByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceSalvage, error) {
	const q = `SELECT salvage_no, reinsurance_ref, net_amount, created_ts, vessel_name, status_code
		FROM qnm.emea_reinsurance_salvage WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSalvageByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSalvage
	for rows.Next() {
		var r EmeaReinsuranceSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ReinsuranceRef, &r.NetAmount, &r.CreatedTs, &r.VesselName, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceSalvageWithinAuthority reconciles emea reinsurance salvage ahead of the audit cut-off.
func IsEmeaReinsuranceSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSalvageWithinTolerance4 screens emea reinsurance salvage for the monthly bordereau.
func IsEmeaReinsuranceSalvageWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceSalvageByNetAmount returns every emea reinsurance salvage matching the net amount.
func (s *Store) FindEmeaReinsuranceSalvageByNetAmount(ctx context.Context, netAmount float64) ([]EmeaReinsuranceSalvage, error) {
	const q = `SELECT salvage_no, reinsurance_ref, net_amount, created_ts, vessel_name, status_code
		FROM qnm.emea_reinsurance_salvage WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSalvageByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSalvage
	for rows.Next() {
		var r EmeaReinsuranceSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ReinsuranceRef, &r.NetAmount, &r.CreatedTs, &r.VesselName, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceSalvageByStatusCode returns every emea reinsurance salvage matching the status code.
func (s *Store) FindEmeaReinsuranceSalvageByStatusCode(ctx context.Context, statusCode string) ([]EmeaReinsuranceSalvage, error) {
	const q = `SELECT salvage_no, reinsurance_ref, net_amount, created_ts, vessel_name, status_code
		FROM qnm.emea_reinsurance_salvage WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSalvageByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSalvage
	for rows.Next() {
		var r EmeaReinsuranceSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ReinsuranceRef, &r.NetAmount, &r.CreatedTs, &r.VesselName, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

