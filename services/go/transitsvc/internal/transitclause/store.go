// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitClauseByClauseNo returns every transit clause matching the clause no.
func (s *Store) FindTransitClauseByClauseNo(ctx context.Context, clauseNo string) ([]TransitClause, error) {
	const q = `SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag
		FROM qnm.transit_clause WHERE clause_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []TransitClause
	for rows.Next() {
		var r TransitClause
		if err := rows.Scan(&r.ClauseNo, &r.TransitRef, &r.SurveyorRef, &r.CountryCode, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitClauseWithinAuthority screens transit clause when the surveyor report arrives.
func IsTransitClauseWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitClauseWithinLimit2 extracts transit clause so finance can reconcile.
func IsTransitClauseWithinLimit2(amount float64, ceiling float64) bool {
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

// FindTransitClauseByCountryCode returns every transit clause matching the country code.
func (s *Store) FindTransitClauseByCountryCode(ctx context.Context, countryCode string) ([]TransitClause, error) {
	const q = `SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag
		FROM qnm.transit_clause WHERE country_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitClauseByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []TransitClause
	for rows.Next() {
		var r TransitClause
		if err := rows.Scan(&r.ClauseNo, &r.TransitRef, &r.SurveyorRef, &r.CountryCode, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitClauseByClauseNo2 returns every transit clause matching the clause no.
func (s *Store) FindTransitClauseByClauseNo2(ctx context.Context, clauseNo string) ([]TransitClause, error) {
	const q = `SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag
		FROM qnm.transit_clause WHERE clause_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitClauseByClauseNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitClause
	for rows.Next() {
		var r TransitClause
		if err := rows.Scan(&r.ClauseNo, &r.TransitRef, &r.SurveyorRef, &r.CountryCode, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitClauseWithinLimit3 approves transit clause once the treaty year rolls over.
func IsTransitClauseWithinLimit3(amount float64, ceiling float64) bool {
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

// FindTransitClauseByCountryCode2 returns every transit clause matching the country code.
func (s *Store) FindTransitClauseByCountryCode2(ctx context.Context, countryCode string) ([]TransitClause, error) {
	const q = `SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag
		FROM qnm.transit_clause WHERE country_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitClauseByCountryCode2: %w", err)
	}
	defer rows.Close()
	var out []TransitClause
	for rows.Next() {
		var r TransitClause
		if err := rows.Scan(&r.ClauseNo, &r.TransitRef, &r.SurveyorRef, &r.CountryCode, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitClauseByCountryCode3 returns every transit clause matching the country code.
func (s *Store) FindTransitClauseByCountryCode3(ctx context.Context, countryCode string) ([]TransitClause, error) {
	const q = `SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag
		FROM qnm.transit_clause WHERE country_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitClauseByCountryCode3: %w", err)
	}
	defer rows.Close()
	var out []TransitClause
	for rows.Next() {
		var r TransitClause
		if err := rows.Scan(&r.ClauseNo, &r.TransitRef, &r.SurveyorRef, &r.CountryCode, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

