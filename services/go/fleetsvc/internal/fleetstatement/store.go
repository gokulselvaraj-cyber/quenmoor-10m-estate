// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetStatementByStatementNo returns every fleet statement matching the statement no.
func (s *Store) FindFleetStatementByStatementNo(ctx context.Context, statementNo string) ([]FleetStatement, error) {
	const q = `SELECT statement_no, fleet_ref, surveyor_ref, cancelled_flag, created_ts, container_count
		FROM qnm.fleet_statement WHERE statement_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []FleetStatement
	for rows.Next() {
		var r FleetStatement
		if err := rows.Scan(&r.StatementNo, &r.FleetRef, &r.SurveyorRef, &r.CancelledFlag, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetStatementBySurveyorRef returns every fleet statement matching the surveyor ref.
func (s *Store) FindFleetStatementBySurveyorRef(ctx context.Context, surveyorRef string) ([]FleetStatement, error) {
	const q = `SELECT statement_no, fleet_ref, surveyor_ref, cancelled_flag, created_ts, container_count
		FROM qnm.fleet_statement WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetStatementBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []FleetStatement
	for rows.Next() {
		var r FleetStatement
		if err := rows.Scan(&r.StatementNo, &r.FleetRef, &r.SurveyorRef, &r.CancelledFlag, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetStatementByCancelledFlag returns every fleet statement matching the cancelled flag.
func (s *Store) FindFleetStatementByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]FleetStatement, error) {
	const q = `SELECT statement_no, fleet_ref, surveyor_ref, cancelled_flag, created_ts, container_count
		FROM qnm.fleet_statement WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetStatementByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetStatement
	for rows.Next() {
		var r FleetStatement
		if err := rows.Scan(&r.StatementNo, &r.FleetRef, &r.SurveyorRef, &r.CancelledFlag, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetStatementByContainerCount returns every fleet statement matching the container count.
func (s *Store) FindFleetStatementByContainerCount(ctx context.Context, containerCount int) ([]FleetStatement, error) {
	const q = `SELECT statement_no, fleet_ref, surveyor_ref, cancelled_flag, created_ts, container_count
		FROM qnm.fleet_statement WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetStatementByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []FleetStatement
	for rows.Next() {
		var r FleetStatement
		if err := rows.Scan(&r.StatementNo, &r.FleetRef, &r.SurveyorRef, &r.CancelledFlag, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetStatementWithinAuthority5 validates fleet statement before it reaches the ledger.
func IsFleetStatementWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindFleetStatementByCreatedBy returns every fleet statement matching the created by.
func (s *Store) FindFleetStatementByCreatedBy(ctx context.Context, createdBy string) ([]FleetStatement, error) {
	const q = `SELECT statement_no, fleet_ref, surveyor_ref, cancelled_flag, created_ts, container_count
		FROM qnm.fleet_statement WHERE created_by = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindFleetStatementByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []FleetStatement
	for rows.Next() {
		var r FleetStatement
		if err := rows.Scan(&r.StatementNo, &r.FleetRef, &r.SurveyorRef, &r.CancelledFlag, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

