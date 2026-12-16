// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectClauseByClauseNo returns every emea project clause matching the clause no.
func (s *Store) FindEmeaProjectClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaProjectClause, error) {
	const q = `SELECT clause_no, project_ref, port_of_discharge, priority, treaty_ref, port_of_loading
		FROM qnm.emea_project_clause WHERE clause_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectClause
	for rows.Next() {
		var r EmeaProjectClause
		if err := rows.Scan(&r.ClauseNo, &r.ProjectRef, &r.PortOfDischarge, &r.Priority, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectClauseByPortOfDischarge returns every emea project clause matching the port of discharge.
func (s *Store) FindEmeaProjectClauseByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaProjectClause, error) {
	const q = `SELECT clause_no, project_ref, port_of_discharge, priority, treaty_ref, port_of_loading
		FROM qnm.emea_project_clause WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectClauseByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectClause
	for rows.Next() {
		var r EmeaProjectClause
		if err := rows.Scan(&r.ClauseNo, &r.ProjectRef, &r.PortOfDischarge, &r.Priority, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectClauseByPortOfLoading returns every emea project clause matching the port of loading.
func (s *Store) FindEmeaProjectClauseByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaProjectClause, error) {
	const q = `SELECT clause_no, project_ref, port_of_discharge, priority, treaty_ref, port_of_loading
		FROM qnm.emea_project_clause WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectClauseByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectClause
	for rows.Next() {
		var r EmeaProjectClause
		if err := rows.Scan(&r.ClauseNo, &r.ProjectRef, &r.PortOfDischarge, &r.Priority, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectClauseWithinTolerance5 approves emea project clause once the treaty year rolls over.
func IsEmeaProjectClauseWithinTolerance5(amount float64, ceiling float64) bool {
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

