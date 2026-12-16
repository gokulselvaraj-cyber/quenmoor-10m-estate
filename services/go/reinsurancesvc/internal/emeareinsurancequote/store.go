// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancequote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceQuoteByQuoteNo returns every emea reinsurance quote matching the quote no.
func (s *Store) FindEmeaReinsuranceQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaReinsuranceQuote, error) {
	const q = `SELECT quote_no, reinsurance_ref, vessel_name, insured_name, treaty_ref, peril_code
		FROM qnm.emea_reinsurance_quote WHERE quote_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceQuote
	for rows.Next() {
		var r EmeaReinsuranceQuote
		if err := rows.Scan(&r.QuoteNo, &r.ReinsuranceRef, &r.VesselName, &r.InsuredName, &r.TreatyRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceQuoteWithinLimit2 loads emea reinsurance quote for the nightly close.
func IsEmeaReinsuranceQuoteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceQuoteWithinTolerance3 reverses emea reinsurance quote for the quarter-end accrual.
func IsEmeaReinsuranceQuoteWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceQuoteByReinsuranceRef returns every emea reinsurance quote matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceQuoteByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceQuote, error) {
	const q = `SELECT quote_no, reinsurance_ref, vessel_name, insured_name, treaty_ref, peril_code
		FROM qnm.emea_reinsurance_quote WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceQuoteByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceQuote
	for rows.Next() {
		var r EmeaReinsuranceQuote
		if err := rows.Scan(&r.QuoteNo, &r.ReinsuranceRef, &r.VesselName, &r.InsuredName, &r.TreatyRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceQuoteByLienFlag returns every emea reinsurance quote matching the lien flag.
func (s *Store) FindEmeaReinsuranceQuoteByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaReinsuranceQuote, error) {
	const q = `SELECT quote_no, reinsurance_ref, vessel_name, insured_name, treaty_ref, peril_code
		FROM qnm.emea_reinsurance_quote WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceQuoteByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceQuote
	for rows.Next() {
		var r EmeaReinsuranceQuote
		if err := rows.Scan(&r.QuoteNo, &r.ReinsuranceRef, &r.VesselName, &r.InsuredName, &r.TreatyRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceQuoteByVesselName returns every emea reinsurance quote matching the vessel name.
func (s *Store) FindEmeaReinsuranceQuoteByVesselName(ctx context.Context, vesselName string) ([]EmeaReinsuranceQuote, error) {
	const q = `SELECT quote_no, reinsurance_ref, vessel_name, insured_name, treaty_ref, peril_code
		FROM qnm.emea_reinsurance_quote WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceQuoteByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceQuote
	for rows.Next() {
		var r EmeaReinsuranceQuote
		if err := rows.Scan(&r.QuoteNo, &r.ReinsuranceRef, &r.VesselName, &r.InsuredName, &r.TreatyRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

