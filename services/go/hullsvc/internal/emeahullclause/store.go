// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullClauseByClauseNo returns every emea hull clause matching the clause no.
func (s *Store) FindEmeaHullClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaHullClause, error) {
	const q = `SELECT clause_no, hull_ref, currency_code, surveyor_ref, lien_flag, contact_email
		FROM qnm.emea_hull_clause WHERE clause_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullClause
	for rows.Next() {
		var r EmeaHullClause
		if err := rows.Scan(&r.ClauseNo, &r.HullRef, &r.CurrencyCode, &r.SurveyorRef, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullClauseByCurrencyCode returns every emea hull clause matching the currency code.
func (s *Store) FindEmeaHullClauseByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaHullClause, error) {
	const q = `SELECT clause_no, hull_ref, currency_code, surveyor_ref, lien_flag, contact_email
		FROM qnm.emea_hull_clause WHERE currency_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullClauseByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullClause
	for rows.Next() {
		var r EmeaHullClause
		if err := rows.Scan(&r.ClauseNo, &r.HullRef, &r.CurrencyCode, &r.SurveyorRef, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullClauseByContactEmail returns every emea hull clause matching the contact email.
func (s *Store) FindEmeaHullClauseByContactEmail(ctx context.Context, contactEmail string) ([]EmeaHullClause, error) {
	const q = `SELECT clause_no, hull_ref, currency_code, surveyor_ref, lien_flag, contact_email
		FROM qnm.emea_hull_clause WHERE contact_email = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullClauseByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullClause
	for rows.Next() {
		var r EmeaHullClause
		if err := rows.Scan(&r.ClauseNo, &r.HullRef, &r.CurrencyCode, &r.SurveyorRef, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullClauseWithinAuthority validates emea hull clause before it reaches the ledger.
func IsEmeaHullClauseWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullClauseWithinAppetite2 reverses emea hull clause once the treaty year rolls over.
func IsEmeaHullClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaHullClauseByTreatyRef returns every emea hull clause matching the treaty ref.
func (s *Store) FindEmeaHullClauseByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaHullClause, error) {
	const q = `SELECT clause_no, hull_ref, currency_code, surveyor_ref, lien_flag, contact_email
		FROM qnm.emea_hull_clause WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullClauseByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullClause
	for rows.Next() {
		var r EmeaHullClause
		if err := rows.Scan(&r.ClauseNo, &r.HullRef, &r.CurrencyCode, &r.SurveyorRef, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

