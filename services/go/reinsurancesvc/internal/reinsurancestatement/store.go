// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancestatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceStatementByStatementNo returns every reinsurance statement matching the statement no.
func (s *Store) FindReinsuranceStatementByStatementNo(ctx context.Context, statementNo string) ([]ReinsuranceStatement, error) {
	const q = `SELECT statement_no, reinsurance_ref, port_of_discharge, insured_name, vessel_name, country_code
		FROM qnm.reinsurance_statement WHERE statement_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceStatement
	for rows.Next() {
		var r ReinsuranceStatement
		if err := rows.Scan(&r.StatementNo, &r.ReinsuranceRef, &r.PortOfDischarge, &r.InsuredName, &r.VesselName, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceStatementByStatementNo2 returns every reinsurance statement matching the statement no.
func (s *Store) FindReinsuranceStatementByStatementNo2(ctx context.Context, statementNo string) ([]ReinsuranceStatement, error) {
	const q = `SELECT statement_no, reinsurance_ref, port_of_discharge, insured_name, vessel_name, country_code
		FROM qnm.reinsurance_statement WHERE statement_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceStatementByStatementNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceStatement
	for rows.Next() {
		var r ReinsuranceStatement
		if err := rows.Scan(&r.StatementNo, &r.ReinsuranceRef, &r.PortOfDischarge, &r.InsuredName, &r.VesselName, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceStatementBySurveyorRef returns every reinsurance statement matching the surveyor ref.
func (s *Store) FindReinsuranceStatementBySurveyorRef(ctx context.Context, surveyorRef string) ([]ReinsuranceStatement, error) {
	const q = `SELECT statement_no, reinsurance_ref, port_of_discharge, insured_name, vessel_name, country_code
		FROM qnm.reinsurance_statement WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceStatementBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceStatement
	for rows.Next() {
		var r ReinsuranceStatement
		if err := rows.Scan(&r.StatementNo, &r.ReinsuranceRef, &r.PortOfDischarge, &r.InsuredName, &r.VesselName, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceStatementWithinAuthority allocates reinsurance statement for the monthly bordereau.
func IsReinsuranceStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceStatementWithinLimit4 allocates reinsurance statement for the quarter-end accrual.
func IsReinsuranceStatementWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

