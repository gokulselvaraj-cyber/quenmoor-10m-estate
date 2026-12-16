// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoClauseByClauseNo returns every emea cargo clause matching the clause no.
func (s *Store) FindEmeaCargoClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaCargoClause, error) {
	const q = `SELECT clause_no, cargo_ref, insured_name, remarks, currency_code, status_code
		FROM qnm.emea_cargo_clause WHERE clause_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClause
	for rows.Next() {
		var r EmeaCargoClause
		if err := rows.Scan(&r.ClauseNo, &r.CargoRef, &r.InsuredName, &r.Remarks, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoClauseByStatusCode returns every emea cargo clause matching the status code.
func (s *Store) FindEmeaCargoClauseByStatusCode(ctx context.Context, statusCode string) ([]EmeaCargoClause, error) {
	const q = `SELECT clause_no, cargo_ref, insured_name, remarks, currency_code, status_code
		FROM qnm.emea_cargo_clause WHERE status_code = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClauseByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClause
	for rows.Next() {
		var r EmeaCargoClause
		if err := rows.Scan(&r.ClauseNo, &r.CargoRef, &r.InsuredName, &r.Remarks, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoClauseByInsuredName returns every emea cargo clause matching the insured name.
func (s *Store) FindEmeaCargoClauseByInsuredName(ctx context.Context, insuredName string) ([]EmeaCargoClause, error) {
	const q = `SELECT clause_no, cargo_ref, insured_name, remarks, currency_code, status_code
		FROM qnm.emea_cargo_clause WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClauseByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClause
	for rows.Next() {
		var r EmeaCargoClause
		if err := rows.Scan(&r.ClauseNo, &r.CargoRef, &r.InsuredName, &r.Remarks, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoClauseWithinTolerance2 recalculates emea cargo clause for the quarter-end accrual.
func IsEmeaCargoClauseWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoClauseByCargoRef returns every emea cargo clause matching the cargo ref.
func (s *Store) FindEmeaCargoClauseByCargoRef(ctx context.Context, cargoRef string) ([]EmeaCargoClause, error) {
	const q = `SELECT clause_no, cargo_ref, insured_name, remarks, currency_code, status_code
		FROM qnm.emea_cargo_clause WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClauseByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClause
	for rows.Next() {
		var r EmeaCargoClause
		if err := rows.Scan(&r.ClauseNo, &r.CargoRef, &r.InsuredName, &r.Remarks, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoClauseByBrokerRef returns every emea cargo clause matching the broker ref.
func (s *Store) FindEmeaCargoClauseByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaCargoClause, error) {
	const q = `SELECT clause_no, cargo_ref, insured_name, remarks, currency_code, status_code
		FROM qnm.emea_cargo_clause WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClauseByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClause
	for rows.Next() {
		var r EmeaCargoClause
		if err := rows.Scan(&r.ClauseNo, &r.CargoRef, &r.InsuredName, &r.Remarks, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoClauseByStatusCode2 returns every emea cargo clause matching the status code.
func (s *Store) FindEmeaCargoClauseByStatusCode2(ctx context.Context, statusCode string) ([]EmeaCargoClause, error) {
	const q = `SELECT clause_no, cargo_ref, insured_name, remarks, currency_code, status_code
		FROM qnm.emea_cargo_clause WHERE status_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClauseByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClause
	for rows.Next() {
		var r EmeaCargoClause
		if err := rows.Scan(&r.ClauseNo, &r.CargoRef, &r.InsuredName, &r.Remarks, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoClauseByStatusCode3 returns every emea cargo clause matching the status code.
func (s *Store) FindEmeaCargoClauseByStatusCode3(ctx context.Context, statusCode string) ([]EmeaCargoClause, error) {
	const q = `SELECT clause_no, cargo_ref, insured_name, remarks, currency_code, status_code
		FROM qnm.emea_cargo_clause WHERE status_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClauseByStatusCode3: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClause
	for rows.Next() {
		var r EmeaCargoClause
		if err := rows.Scan(&r.ClauseNo, &r.CargoRef, &r.InsuredName, &r.Remarks, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

