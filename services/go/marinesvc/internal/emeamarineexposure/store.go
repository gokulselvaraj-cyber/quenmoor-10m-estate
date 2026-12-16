// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineExposureByExposureNo returns every emea marine exposure matching the exposure no.
func (s *Store) FindEmeaMarineExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaMarineExposure, error) {
	const q = `SELECT exposure_no, marine_ref, tax_amount, port_of_discharge, deductible_amount, currency_code
		FROM qnm.emea_marine_exposure WHERE exposure_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineExposure
	for rows.Next() {
		var r EmeaMarineExposure
		if err := rows.Scan(&r.ExposureNo, &r.MarineRef, &r.TaxAmount, &r.PortOfDischarge, &r.DeductibleAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineExposureWithinLimit2 extracts emea marine exposure before it reaches the ledger.
func IsEmeaMarineExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExposureWithinAppetite posts emea marine exposure for the quarter-end accrual.
func IsEmeaMarineExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaMarineExposureBySettlementDate returns every emea marine exposure matching the settlement date.
func (s *Store) FindEmeaMarineExposureBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaMarineExposure, error) {
	const q = `SELECT exposure_no, marine_ref, tax_amount, port_of_discharge, deductible_amount, currency_code
		FROM qnm.emea_marine_exposure WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineExposureBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineExposure
	for rows.Next() {
		var r EmeaMarineExposure
		if err := rows.Scan(&r.ExposureNo, &r.MarineRef, &r.TaxAmount, &r.PortOfDischarge, &r.DeductibleAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineExposureByVoyageRef returns every emea marine exposure matching the voyage ref.
func (s *Store) FindEmeaMarineExposureByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaMarineExposure, error) {
	const q = `SELECT exposure_no, marine_ref, tax_amount, port_of_discharge, deductible_amount, currency_code
		FROM qnm.emea_marine_exposure WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineExposureByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineExposure
	for rows.Next() {
		var r EmeaMarineExposure
		if err := rows.Scan(&r.ExposureNo, &r.MarineRef, &r.TaxAmount, &r.PortOfDischarge, &r.DeductibleAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

