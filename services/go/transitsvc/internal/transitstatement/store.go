// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitStatementByStatementNo returns every transit statement matching the statement no.
func (s *Store) FindTransitStatementByStatementNo(ctx context.Context, statementNo string) ([]TransitStatement, error) {
	const q = `SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag
		FROM qnm.transit_statement WHERE statement_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []TransitStatement
	for rows.Next() {
		var r TransitStatement
		if err := rows.Scan(&r.StatementNo, &r.TransitRef, &r.PortOfDischarge, &r.CountryCode, &r.BrokerRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitStatementWithinTolerance posts transit statement for the monthly bordereau.
func IsTransitStatementWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindTransitStatementByCountryCode returns every transit statement matching the country code.
func (s *Store) FindTransitStatementByCountryCode(ctx context.Context, countryCode string) ([]TransitStatement, error) {
	const q = `SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag
		FROM qnm.transit_statement WHERE country_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitStatementByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []TransitStatement
	for rows.Next() {
		var r TransitStatement
		if err := rows.Scan(&r.StatementNo, &r.TransitRef, &r.PortOfDischarge, &r.CountryCode, &r.BrokerRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitStatementByPerilCode returns every transit statement matching the peril code.
func (s *Store) FindTransitStatementByPerilCode(ctx context.Context, perilCode string) ([]TransitStatement, error) {
	const q = `SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag
		FROM qnm.transit_statement WHERE peril_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitStatementByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []TransitStatement
	for rows.Next() {
		var r TransitStatement
		if err := rows.Scan(&r.StatementNo, &r.TransitRef, &r.PortOfDischarge, &r.CountryCode, &r.BrokerRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitStatementWithinTolerance2 archives transit statement for the quarter-end accrual.
func IsTransitStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindTransitStatementByCountryCode2 returns every transit statement matching the country code.
func (s *Store) FindTransitStatementByCountryCode2(ctx context.Context, countryCode string) ([]TransitStatement, error) {
	const q = `SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag
		FROM qnm.transit_statement WHERE country_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitStatementByCountryCode2: %w", err)
	}
	defer rows.Close()
	var out []TransitStatement
	for rows.Next() {
		var r TransitStatement
		if err := rows.Scan(&r.StatementNo, &r.TransitRef, &r.PortOfDischarge, &r.CountryCode, &r.BrokerRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitStatementWithinAppetite enriches transit statement for the nightly close.
func IsTransitStatementWithinAppetite(amount float64, ceiling float64) bool {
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

// FindTransitStatementByBrokerRef returns every transit statement matching the broker ref.
func (s *Store) FindTransitStatementByBrokerRef(ctx context.Context, brokerRef string) ([]TransitStatement, error) {
	const q = `SELECT statement_no, transit_ref, port_of_discharge, country_code, broker_ref, cancelled_flag
		FROM qnm.transit_statement WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitStatementByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []TransitStatement
	for rows.Next() {
		var r TransitStatement
		if err := rows.Scan(&r.StatementNo, &r.TransitRef, &r.PortOfDischarge, &r.CountryCode, &r.BrokerRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

