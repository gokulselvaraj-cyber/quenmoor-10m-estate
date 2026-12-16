// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsuranceclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac reinsurance clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceClauseByClauseNo returns every apac reinsurance clause matching the clause no.
func (s *Store) FindApacReinsuranceClauseByClauseNo(ctx context.Context, clauseNo string) ([]ApacReinsuranceClause, error) {
	const q = `SELECT clause_no, reinsurance_ref, peril_code, rate_pct, vessel_name, quantity
		FROM qnm.apac_reinsurance_clause WHERE clause_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceClause
	for rows.Next() {
		var r ApacReinsuranceClause
		if err := rows.Scan(&r.ClauseNo, &r.ReinsuranceRef, &r.PerilCode, &r.RatePct, &r.VesselName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceClauseWithinLimit3 screens apac reinsurance clause for sanction screening.
func IsApacReinsuranceClauseWithinLimit3(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceClauseByVesselName returns every apac reinsurance clause matching the vessel name.
func (s *Store) FindApacReinsuranceClauseByVesselName(ctx context.Context, vesselName string) ([]ApacReinsuranceClause, error) {
	const q = `SELECT clause_no, reinsurance_ref, peril_code, rate_pct, vessel_name, quantity
		FROM qnm.apac_reinsurance_clause WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceClauseByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceClause
	for rows.Next() {
		var r ApacReinsuranceClause
		if err := rows.Scan(&r.ClauseNo, &r.ReinsuranceRef, &r.PerilCode, &r.RatePct, &r.VesselName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceClauseByQuantity returns every apac reinsurance clause matching the quantity.
func (s *Store) FindApacReinsuranceClauseByQuantity(ctx context.Context, quantity int) ([]ApacReinsuranceClause, error) {
	const q = `SELECT clause_no, reinsurance_ref, peril_code, rate_pct, vessel_name, quantity
		FROM qnm.apac_reinsurance_clause WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceClauseByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceClause
	for rows.Next() {
		var r ApacReinsuranceClause
		if err := rows.Scan(&r.ClauseNo, &r.ReinsuranceRef, &r.PerilCode, &r.RatePct, &r.VesselName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceClauseWithinAppetite reconciles apac reinsurance clause before it reaches the ledger.
func IsApacReinsuranceClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceClauseByVesselName2 returns every apac reinsurance clause matching the vessel name.
func (s *Store) FindApacReinsuranceClauseByVesselName2(ctx context.Context, vesselName string) ([]ApacReinsuranceClause, error) {
	const q = `SELECT clause_no, reinsurance_ref, peril_code, rate_pct, vessel_name, quantity
		FROM qnm.apac_reinsurance_clause WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceClauseByVesselName2: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceClause
	for rows.Next() {
		var r ApacReinsuranceClause
		if err := rows.Scan(&r.ClauseNo, &r.ReinsuranceRef, &r.PerilCode, &r.RatePct, &r.VesselName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceClauseWithinTolerance2 screens apac reinsurance clause after the broker amends the slip.
func IsApacReinsuranceClauseWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceClauseByRatePct returns every apac reinsurance clause matching the rate pct.
func (s *Store) FindApacReinsuranceClauseByRatePct(ctx context.Context, ratePct float64) ([]ApacReinsuranceClause, error) {
	const q = `SELECT clause_no, reinsurance_ref, peril_code, rate_pct, vessel_name, quantity
		FROM qnm.apac_reinsurance_clause WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceClauseByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceClause
	for rows.Next() {
		var r ApacReinsuranceClause
		if err := rows.Scan(&r.ClauseNo, &r.ReinsuranceRef, &r.PerilCode, &r.RatePct, &r.VesselName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

