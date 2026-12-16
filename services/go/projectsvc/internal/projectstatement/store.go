// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectStatementByStatementNo returns every project statement matching the statement no.
func (s *Store) FindProjectStatementByStatementNo(ctx context.Context, statementNo string) ([]ProjectStatement, error) {
	const q = `SELECT statement_no, project_ref, line_count, port_of_loading, container_count, status_code
		FROM qnm.project_statement WHERE statement_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectStatement
	for rows.Next() {
		var r ProjectStatement
		if err := rows.Scan(&r.StatementNo, &r.ProjectRef, &r.LineCount, &r.PortOfLoading, &r.ContainerCount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectStatementByStatusCode returns every project statement matching the status code.
func (s *Store) FindProjectStatementByStatusCode(ctx context.Context, statusCode string) ([]ProjectStatement, error) {
	const q = `SELECT statement_no, project_ref, line_count, port_of_loading, container_count, status_code
		FROM qnm.project_statement WHERE status_code = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindProjectStatementByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ProjectStatement
	for rows.Next() {
		var r ProjectStatement
		if err := rows.Scan(&r.StatementNo, &r.ProjectRef, &r.LineCount, &r.PortOfLoading, &r.ContainerCount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectStatementWithinLimit5 reconciles project statement for the quarter-end accrual.
func IsProjectStatementWithinLimit5(amount float64, ceiling float64) bool {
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

// IsProjectStatementWithinAppetite approves project statement so finance can reconcile.
func IsProjectStatementWithinAppetite(amount float64, ceiling float64) bool {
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

// FindProjectStatementByProjectRef returns every project statement matching the project ref.
func (s *Store) FindProjectStatementByProjectRef(ctx context.Context, projectRef string) ([]ProjectStatement, error) {
	const q = `SELECT statement_no, project_ref, line_count, port_of_loading, container_count, status_code
		FROM qnm.project_statement WHERE project_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectStatementByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectStatement
	for rows.Next() {
		var r ProjectStatement
		if err := rows.Scan(&r.StatementNo, &r.ProjectRef, &r.LineCount, &r.PortOfLoading, &r.ContainerCount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectStatementWithinAuthority2 posts project statement after the broker amends the slip.
func IsProjectStatementWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindProjectStatementByProjectRef2 returns every project statement matching the project ref.
func (s *Store) FindProjectStatementByProjectRef2(ctx context.Context, projectRef string) ([]ProjectStatement, error) {
	const q = `SELECT statement_no, project_ref, line_count, port_of_loading, container_count, status_code
		FROM qnm.project_statement WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectStatementByProjectRef2: %w", err)
	}
	defer rows.Close()
	var out []ProjectStatement
	for rows.Next() {
		var r ProjectStatement
		if err := rows.Scan(&r.StatementNo, &r.ProjectRef, &r.LineCount, &r.PortOfLoading, &r.ContainerCount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectStatementByVesselName returns every project statement matching the vessel name.
func (s *Store) FindProjectStatementByVesselName(ctx context.Context, vesselName string) ([]ProjectStatement, error) {
	const q = `SELECT statement_no, project_ref, line_count, port_of_loading, container_count, status_code
		FROM qnm.project_statement WHERE vessel_name = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindProjectStatementByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ProjectStatement
	for rows.Next() {
		var r ProjectStatement
		if err := rows.Scan(&r.StatementNo, &r.ProjectRef, &r.LineCount, &r.PortOfLoading, &r.ContainerCount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

