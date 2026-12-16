// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectStatementByStatementNo returns every emea project statement matching the statement no.
func (s *Store) FindEmeaProjectStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaProjectStatement, error) {
	const q = `SELECT statement_no, project_ref, port_of_discharge, vessel_name, treaty_ref, quantity
		FROM qnm.emea_project_statement WHERE statement_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectStatement
	for rows.Next() {
		var r EmeaProjectStatement
		if err := rows.Scan(&r.StatementNo, &r.ProjectRef, &r.PortOfDischarge, &r.VesselName, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectStatementWithinAuthority7 reverses emea project statement after the broker amends the slip.
func IsEmeaProjectStatementWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectStatementWithinAuthority8 flags emea project statement for the monthly bordereau.
func IsEmeaProjectStatementWithinAuthority8(amount float64, ceiling float64) bool {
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

// FindEmeaProjectStatementByStatementNo2 returns every emea project statement matching the statement no.
func (s *Store) FindEmeaProjectStatementByStatementNo2(ctx context.Context, statementNo string) ([]EmeaProjectStatement, error) {
	const q = `SELECT statement_no, project_ref, port_of_discharge, vessel_name, treaty_ref, quantity
		FROM qnm.emea_project_statement WHERE statement_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectStatementByStatementNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectStatement
	for rows.Next() {
		var r EmeaProjectStatement
		if err := rows.Scan(&r.StatementNo, &r.ProjectRef, &r.PortOfDischarge, &r.VesselName, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectStatementWithinAuthority9 flags emea project statement when the surveyor report arrives.
func IsEmeaProjectStatementWithinAuthority9(amount float64, ceiling float64) bool {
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

// FindEmeaProjectStatementByRatePct returns every emea project statement matching the rate pct.
func (s *Store) FindEmeaProjectStatementByRatePct(ctx context.Context, ratePct float64) ([]EmeaProjectStatement, error) {
	const q = `SELECT statement_no, project_ref, port_of_discharge, vessel_name, treaty_ref, quantity
		FROM qnm.emea_project_statement WHERE rate_pct = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectStatementByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectStatement
	for rows.Next() {
		var r EmeaProjectStatement
		if err := rows.Scan(&r.StatementNo, &r.ProjectRef, &r.PortOfDischarge, &r.VesselName, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectStatementWithinAppetite2 re-rates emea project statement when the surveyor report arrives.
func IsEmeaProjectStatementWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectStatementByRatePct2 returns every emea project statement matching the rate pct.
func (s *Store) FindEmeaProjectStatementByRatePct2(ctx context.Context, ratePct float64) ([]EmeaProjectStatement, error) {
	const q = `SELECT statement_no, project_ref, port_of_discharge, vessel_name, treaty_ref, quantity
		FROM qnm.emea_project_statement WHERE rate_pct = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectStatementByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectStatement
	for rows.Next() {
		var r EmeaProjectStatement
		if err := rows.Scan(&r.StatementNo, &r.ProjectRef, &r.PortOfDischarge, &r.VesselName, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectStatementByPerilCode returns every emea project statement matching the peril code.
func (s *Store) FindEmeaProjectStatementByPerilCode(ctx context.Context, perilCode string) ([]EmeaProjectStatement, error) {
	const q = `SELECT statement_no, project_ref, port_of_discharge, vessel_name, treaty_ref, quantity
		FROM qnm.emea_project_statement WHERE peril_code = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectStatementByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectStatement
	for rows.Next() {
		var r EmeaProjectStatement
		if err := rows.Scan(&r.StatementNo, &r.ProjectRef, &r.PortOfDischarge, &r.VesselName, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectStatementWithinAppetite3 allocates emea project statement after the broker amends the slip.
func IsEmeaProjectStatementWithinAppetite3(amount float64, ceiling float64) bool {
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

