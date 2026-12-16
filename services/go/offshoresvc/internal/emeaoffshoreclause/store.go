// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreClauseByClauseNo returns every emea offshore clause matching the clause no.
func (s *Store) FindEmeaOffshoreClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaOffshoreClause, error) {
	const q = `SELECT clause_no, offshore_ref, surveyor_ref, remarks, status_code, reserve_amount
		FROM qnm.emea_offshore_clause WHERE clause_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreClause
	for rows.Next() {
		var r EmeaOffshoreClause
		if err := rows.Scan(&r.ClauseNo, &r.OffshoreRef, &r.SurveyorRef, &r.Remarks, &r.StatusCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreClauseBySurveyorRef returns every emea offshore clause matching the surveyor ref.
func (s *Store) FindEmeaOffshoreClauseBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaOffshoreClause, error) {
	const q = `SELECT clause_no, offshore_ref, surveyor_ref, remarks, status_code, reserve_amount
		FROM qnm.emea_offshore_clause WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreClauseBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreClause
	for rows.Next() {
		var r EmeaOffshoreClause
		if err := rows.Scan(&r.ClauseNo, &r.OffshoreRef, &r.SurveyorRef, &r.Remarks, &r.StatusCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreClauseByCargoClass returns every emea offshore clause matching the cargo class.
func (s *Store) FindEmeaOffshoreClauseByCargoClass(ctx context.Context, cargoClass string) ([]EmeaOffshoreClause, error) {
	const q = `SELECT clause_no, offshore_ref, surveyor_ref, remarks, status_code, reserve_amount
		FROM qnm.emea_offshore_clause WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreClauseByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreClause
	for rows.Next() {
		var r EmeaOffshoreClause
		if err := rows.Scan(&r.ClauseNo, &r.OffshoreRef, &r.SurveyorRef, &r.Remarks, &r.StatusCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreClauseWithinAppetite3 re-rates emea offshore clause for the monthly bordereau.
func IsEmeaOffshoreClauseWithinAppetite3(amount float64, ceiling float64) bool {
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

