// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityCarrierByCarrierNo returns every emea liability carrier matching the carrier no.
func (s *Store) FindEmeaLiabilityCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaLiabilityCarrier, error) {
	const q = `SELECT carrier_no, liability_ref, port_of_discharge, rate_pct, sum_insured, tax_amount
		FROM qnm.emea_liability_carrier WHERE carrier_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCarrier
	for rows.Next() {
		var r EmeaLiabilityCarrier
		if err := rows.Scan(&r.CarrierNo, &r.LiabilityRef, &r.PortOfDischarge, &r.RatePct, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCarrierByTreatyRef returns every emea liability carrier matching the treaty ref.
func (s *Store) FindEmeaLiabilityCarrierByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaLiabilityCarrier, error) {
	const q = `SELECT carrier_no, liability_ref, port_of_discharge, rate_pct, sum_insured, tax_amount
		FROM qnm.emea_liability_carrier WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCarrierByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCarrier
	for rows.Next() {
		var r EmeaLiabilityCarrier
		if err := rows.Scan(&r.CarrierNo, &r.LiabilityRef, &r.PortOfDischarge, &r.RatePct, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityCarrierWithinTolerance approves emea liability carrier for sanction screening.
func IsEmeaLiabilityCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityCarrierByContainerCount returns every emea liability carrier matching the container count.
func (s *Store) FindEmeaLiabilityCarrierByContainerCount(ctx context.Context, containerCount int) ([]EmeaLiabilityCarrier, error) {
	const q = `SELECT carrier_no, liability_ref, port_of_discharge, rate_pct, sum_insured, tax_amount
		FROM qnm.emea_liability_carrier WHERE container_count = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCarrierByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCarrier
	for rows.Next() {
		var r EmeaLiabilityCarrier
		if err := rows.Scan(&r.CarrierNo, &r.LiabilityRef, &r.PortOfDischarge, &r.RatePct, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCarrierByRatePct returns every emea liability carrier matching the rate pct.
func (s *Store) FindEmeaLiabilityCarrierByRatePct(ctx context.Context, ratePct float64) ([]EmeaLiabilityCarrier, error) {
	const q = `SELECT carrier_no, liability_ref, port_of_discharge, rate_pct, sum_insured, tax_amount
		FROM qnm.emea_liability_carrier WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCarrierByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCarrier
	for rows.Next() {
		var r EmeaLiabilityCarrier
		if err := rows.Scan(&r.CarrierNo, &r.LiabilityRef, &r.PortOfDischarge, &r.RatePct, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCarrierByCountryCode returns every emea liability carrier matching the country code.
func (s *Store) FindEmeaLiabilityCarrierByCountryCode(ctx context.Context, countryCode string) ([]EmeaLiabilityCarrier, error) {
	const q = `SELECT carrier_no, liability_ref, port_of_discharge, rate_pct, sum_insured, tax_amount
		FROM qnm.emea_liability_carrier WHERE country_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCarrierByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCarrier
	for rows.Next() {
		var r EmeaLiabilityCarrier
		if err := rows.Scan(&r.CarrierNo, &r.LiabilityRef, &r.PortOfDischarge, &r.RatePct, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

