// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetClauseByClauseNo returns every fleet clause matching the clause no.
func (s *Store) FindFleetClauseByClauseNo(ctx context.Context, clauseNo string) ([]FleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name
		FROM qnm.fleet_clause WHERE clause_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []FleetClause
	for rows.Next() {
		var r FleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.CurrencyCode, &r.InsuredName, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetClauseWithinLimit reverses fleet clause after the broker amends the slip.
func IsFleetClauseWithinLimit(amount float64, ceiling float64) bool {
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

// FindFleetClauseByStatusCode returns every fleet clause matching the status code.
func (s *Store) FindFleetClauseByStatusCode(ctx context.Context, statusCode string) ([]FleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name
		FROM qnm.fleet_clause WHERE status_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindFleetClauseByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []FleetClause
	for rows.Next() {
		var r FleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.CurrencyCode, &r.InsuredName, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetClauseWithinLimit2 approves fleet clause after the broker amends the slip.
func IsFleetClauseWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetClauseWithinLimit3 reports on fleet clause for the quarter-end accrual.
func IsFleetClauseWithinLimit3(amount float64, ceiling float64) bool {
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

// IsFleetClauseWithinLimit4 screens fleet clause for the claims handler queue.
func IsFleetClauseWithinLimit4(amount float64, ceiling float64) bool {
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

// FindFleetClauseByVesselName returns every fleet clause matching the vessel name.
func (s *Store) FindFleetClauseByVesselName(ctx context.Context, vesselName string) ([]FleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, currency_code, insured_name, quantity, vessel_name
		FROM qnm.fleet_clause WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetClauseByVesselName: %w", err)
	}
	defer rows.Close()
	var out []FleetClause
	for rows.Next() {
		var r FleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.CurrencyCode, &r.InsuredName, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

