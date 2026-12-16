// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac fleet clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetClauseByClauseNo returns every apac fleet clause matching the clause no.
func (s *Store) FindApacFleetClauseByClauseNo(ctx context.Context, clauseNo string) ([]ApacFleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, port_of_loading, line_count, quantity, container_count
		FROM qnm.apac_fleet_clause WHERE clause_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetClause
	for rows.Next() {
		var r ApacFleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.PortOfLoading, &r.LineCount, &r.Quantity, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetClauseWithinAppetite4 re-rates apac fleet clause for sanction screening.
func IsApacFleetClauseWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacFleetClauseWithinTolerance2 reverses apac fleet clause for sanction screening.
func IsApacFleetClauseWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacFleetClauseWithinAppetite5 approves apac fleet clause ahead of the audit cut-off.
func IsApacFleetClauseWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindApacFleetClauseByFleetRef returns every apac fleet clause matching the fleet ref.
func (s *Store) FindApacFleetClauseByFleetRef(ctx context.Context, fleetRef string) ([]ApacFleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, port_of_loading, line_count, quantity, container_count
		FROM qnm.apac_fleet_clause WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetClauseByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetClause
	for rows.Next() {
		var r ApacFleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.PortOfLoading, &r.LineCount, &r.Quantity, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

