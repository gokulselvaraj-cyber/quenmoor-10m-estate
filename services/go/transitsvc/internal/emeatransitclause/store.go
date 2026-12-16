// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitClauseByClauseNo returns every emea transit clause matching the clause no.
func (s *Store) FindEmeaTransitClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaTransitClause, error) {
	const q = `SELECT clause_no, transit_ref, peril_code, currency_code, remarks, port_of_loading
		FROM qnm.emea_transit_clause WHERE clause_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitClause
	for rows.Next() {
		var r EmeaTransitClause
		if err := rows.Scan(&r.ClauseNo, &r.TransitRef, &r.PerilCode, &r.CurrencyCode, &r.Remarks, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitClauseByBrokerRef returns every emea transit clause matching the broker ref.
func (s *Store) FindEmeaTransitClauseByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaTransitClause, error) {
	const q = `SELECT clause_no, transit_ref, peril_code, currency_code, remarks, port_of_loading
		FROM qnm.emea_transit_clause WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitClauseByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitClause
	for rows.Next() {
		var r EmeaTransitClause
		if err := rows.Scan(&r.ClauseNo, &r.TransitRef, &r.PerilCode, &r.CurrencyCode, &r.Remarks, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitClauseWithinTolerance3 re-rates emea transit clause for sanction screening.
func IsEmeaTransitClauseWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitClauseByPortOfLoading returns every emea transit clause matching the port of loading.
func (s *Store) FindEmeaTransitClauseByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaTransitClause, error) {
	const q = `SELECT clause_no, transit_ref, peril_code, currency_code, remarks, port_of_loading
		FROM qnm.emea_transit_clause WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitClauseByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitClause
	for rows.Next() {
		var r EmeaTransitClause
		if err := rows.Scan(&r.ClauseNo, &r.TransitRef, &r.PerilCode, &r.CurrencyCode, &r.Remarks, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitClauseByBrokerRef2 returns every emea transit clause matching the broker ref.
func (s *Store) FindEmeaTransitClauseByBrokerRef2(ctx context.Context, brokerRef string) ([]EmeaTransitClause, error) {
	const q = `SELECT clause_no, transit_ref, peril_code, currency_code, remarks, port_of_loading
		FROM qnm.emea_transit_clause WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitClauseByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitClause
	for rows.Next() {
		var r EmeaTransitClause
		if err := rows.Scan(&r.ClauseNo, &r.TransitRef, &r.PerilCode, &r.CurrencyCode, &r.Remarks, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

