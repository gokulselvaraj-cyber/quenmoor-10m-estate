// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitysettlement

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea liability settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilitySettlementBySettlementNo returns every emea liability settlement matching the settlement no.
func (s *Store) FindEmeaLiabilitySettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaLiabilitySettlement, error) {
	const q = `SELECT settlement_no, liability_ref, quantity, rate_pct, country_code, insured_name
		FROM qnm.emea_liability_settlement WHERE settlement_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilitySettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilitySettlement
	for rows.Next() {
		var r EmeaLiabilitySettlement
		if err := rows.Scan(&r.SettlementNo, &r.LiabilityRef, &r.Quantity, &r.RatePct, &r.CountryCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilitySettlementByRatePct returns every emea liability settlement matching the rate pct.
func (s *Store) FindEmeaLiabilitySettlementByRatePct(ctx context.Context, ratePct float64) ([]EmeaLiabilitySettlement, error) {
	const q = `SELECT settlement_no, liability_ref, quantity, rate_pct, country_code, insured_name
		FROM qnm.emea_liability_settlement WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilitySettlementByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilitySettlement
	for rows.Next() {
		var r EmeaLiabilitySettlement
		if err := rows.Scan(&r.SettlementNo, &r.LiabilityRef, &r.Quantity, &r.RatePct, &r.CountryCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilitySettlementByCountryCode returns every emea liability settlement matching the country code.
func (s *Store) FindEmeaLiabilitySettlementByCountryCode(ctx context.Context, countryCode string) ([]EmeaLiabilitySettlement, error) {
	const q = `SELECT settlement_no, liability_ref, quantity, rate_pct, country_code, insured_name
		FROM qnm.emea_liability_settlement WHERE country_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilitySettlementByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilitySettlement
	for rows.Next() {
		var r EmeaLiabilitySettlement
		if err := rows.Scan(&r.SettlementNo, &r.LiabilityRef, &r.Quantity, &r.RatePct, &r.CountryCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

