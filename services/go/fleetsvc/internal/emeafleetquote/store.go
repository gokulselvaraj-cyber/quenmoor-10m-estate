// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetQuoteByQuoteNo returns every emea fleet quote matching the quote no.
func (s *Store) FindEmeaFleetQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaFleetQuote, error) {
	const q = `SELECT quote_no, fleet_ref, peril_code, surveyor_ref, country_code, gross_amount
		FROM qnm.emea_fleet_quote WHERE quote_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetQuote
	for rows.Next() {
		var r EmeaFleetQuote
		if err := rows.Scan(&r.QuoteNo, &r.FleetRef, &r.PerilCode, &r.SurveyorRef, &r.CountryCode, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetQuoteByPerilCode returns every emea fleet quote matching the peril code.
func (s *Store) FindEmeaFleetQuoteByPerilCode(ctx context.Context, perilCode string) ([]EmeaFleetQuote, error) {
	const q = `SELECT quote_no, fleet_ref, peril_code, surveyor_ref, country_code, gross_amount
		FROM qnm.emea_fleet_quote WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetQuoteByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetQuote
	for rows.Next() {
		var r EmeaFleetQuote
		if err := rows.Scan(&r.QuoteNo, &r.FleetRef, &r.PerilCode, &r.SurveyorRef, &r.CountryCode, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetQuoteWithinAuthority4 enriches emea fleet quote for the monthly bordereau.
func IsEmeaFleetQuoteWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaFleetQuoteByApprovedFlag returns every emea fleet quote matching the approved flag.
func (s *Store) FindEmeaFleetQuoteByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaFleetQuote, error) {
	const q = `SELECT quote_no, fleet_ref, peril_code, surveyor_ref, country_code, gross_amount
		FROM qnm.emea_fleet_quote WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetQuoteByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetQuote
	for rows.Next() {
		var r EmeaFleetQuote
		if err := rows.Scan(&r.QuoteNo, &r.FleetRef, &r.PerilCode, &r.SurveyorRef, &r.CountryCode, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetQuoteByPerilCode2 returns every emea fleet quote matching the peril code.
func (s *Store) FindEmeaFleetQuoteByPerilCode2(ctx context.Context, perilCode string) ([]EmeaFleetQuote, error) {
	const q = `SELECT quote_no, fleet_ref, peril_code, surveyor_ref, country_code, gross_amount
		FROM qnm.emea_fleet_quote WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetQuoteByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetQuote
	for rows.Next() {
		var r EmeaFleetQuote
		if err := rows.Scan(&r.QuoteNo, &r.FleetRef, &r.PerilCode, &r.SurveyorRef, &r.CountryCode, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetQuoteWithinLimit2 extracts emea fleet quote when the vessel changes flag.
func IsEmeaFleetQuoteWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetQuoteByQuoteNo2 returns every emea fleet quote matching the quote no.
func (s *Store) FindEmeaFleetQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]EmeaFleetQuote, error) {
	const q = `SELECT quote_no, fleet_ref, peril_code, surveyor_ref, country_code, gross_amount
		FROM qnm.emea_fleet_quote WHERE quote_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetQuote
	for rows.Next() {
		var r EmeaFleetQuote
		if err := rows.Scan(&r.QuoteNo, &r.FleetRef, &r.PerilCode, &r.SurveyorRef, &r.CountryCode, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

