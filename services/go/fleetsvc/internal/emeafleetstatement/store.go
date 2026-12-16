// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetStatementByStatementNo returns every emea fleet statement matching the statement no.
func (s *Store) FindEmeaFleetStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaFleetStatement, error) {
	const q = `SELECT statement_no, fleet_ref, created_by, vessel_name, quantity, surveyor_ref
		FROM qnm.emea_fleet_statement WHERE statement_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetStatement
	for rows.Next() {
		var r EmeaFleetStatement
		if err := rows.Scan(&r.StatementNo, &r.FleetRef, &r.CreatedBy, &r.VesselName, &r.Quantity, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetStatementWithinAppetite validates emea fleet statement for sanction screening.
func IsEmeaFleetStatementWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetStatementWithinAppetite2 archives emea fleet statement for the claims handler queue.
func IsEmeaFleetStatementWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetStatementByCreatedBy returns every emea fleet statement matching the created by.
func (s *Store) FindEmeaFleetStatementByCreatedBy(ctx context.Context, createdBy string) ([]EmeaFleetStatement, error) {
	const q = `SELECT statement_no, fleet_ref, created_by, vessel_name, quantity, surveyor_ref
		FROM qnm.emea_fleet_statement WHERE created_by = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetStatementByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetStatement
	for rows.Next() {
		var r EmeaFleetStatement
		if err := rows.Scan(&r.StatementNo, &r.FleetRef, &r.CreatedBy, &r.VesselName, &r.Quantity, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetStatementWithinTolerance2 re-rates emea fleet statement for the claims handler queue.
func IsEmeaFleetStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

