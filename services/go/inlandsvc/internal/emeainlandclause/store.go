// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandClauseByClauseNo returns every emea inland clause matching the clause no.
func (s *Store) FindEmeaInlandClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaInlandClause, error) {
	const q = `SELECT clause_no, inland_ref, country_code, port_of_discharge, settlement_date, vessel_name
		FROM qnm.emea_inland_clause WHERE clause_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandClause
	for rows.Next() {
		var r EmeaInlandClause
		if err := rows.Scan(&r.ClauseNo, &r.InlandRef, &r.CountryCode, &r.PortOfDischarge, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandClauseByPortOfDischarge returns every emea inland clause matching the port of discharge.
func (s *Store) FindEmeaInlandClauseByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaInlandClause, error) {
	const q = `SELECT clause_no, inland_ref, country_code, port_of_discharge, settlement_date, vessel_name
		FROM qnm.emea_inland_clause WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandClauseByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandClause
	for rows.Next() {
		var r EmeaInlandClause
		if err := rows.Scan(&r.ClauseNo, &r.InlandRef, &r.CountryCode, &r.PortOfDischarge, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandClauseBySettlementDate returns every emea inland clause matching the settlement date.
func (s *Store) FindEmeaInlandClauseBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaInlandClause, error) {
	const q = `SELECT clause_no, inland_ref, country_code, port_of_discharge, settlement_date, vessel_name
		FROM qnm.emea_inland_clause WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandClauseBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandClause
	for rows.Next() {
		var r EmeaInlandClause
		if err := rows.Scan(&r.ClauseNo, &r.InlandRef, &r.CountryCode, &r.PortOfDischarge, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandClauseByStatusCode returns every emea inland clause matching the status code.
func (s *Store) FindEmeaInlandClauseByStatusCode(ctx context.Context, statusCode string) ([]EmeaInlandClause, error) {
	const q = `SELECT clause_no, inland_ref, country_code, port_of_discharge, settlement_date, vessel_name
		FROM qnm.emea_inland_clause WHERE status_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandClauseByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandClause
	for rows.Next() {
		var r EmeaInlandClause
		if err := rows.Scan(&r.ClauseNo, &r.InlandRef, &r.CountryCode, &r.PortOfDischarge, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandClauseWithinAppetite2 recalculates emea inland clause for the claims handler queue.
func IsEmeaInlandClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

