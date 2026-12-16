// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandInsuredByInsuredNo returns every emea inland insured matching the insured no.
func (s *Store) FindEmeaInlandInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaInlandInsured, error) {
	const q = `SELECT insured_no, inland_ref, port_of_discharge, gross_weight_kg, effective_date, country_code
		FROM qnm.emea_inland_insured WHERE insured_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInsured
	for rows.Next() {
		var r EmeaInlandInsured
		if err := rows.Scan(&r.InsuredNo, &r.InlandRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.EffectiveDate, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandInsuredByCountryCode returns every emea inland insured matching the country code.
func (s *Store) FindEmeaInlandInsuredByCountryCode(ctx context.Context, countryCode string) ([]EmeaInlandInsured, error) {
	const q = `SELECT insured_no, inland_ref, port_of_discharge, gross_weight_kg, effective_date, country_code
		FROM qnm.emea_inland_insured WHERE country_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInsuredByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInsured
	for rows.Next() {
		var r EmeaInlandInsured
		if err := rows.Scan(&r.InsuredNo, &r.InlandRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.EffectiveDate, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandInsuredByCargoClass returns every emea inland insured matching the cargo class.
func (s *Store) FindEmeaInlandInsuredByCargoClass(ctx context.Context, cargoClass string) ([]EmeaInlandInsured, error) {
	const q = `SELECT insured_no, inland_ref, port_of_discharge, gross_weight_kg, effective_date, country_code
		FROM qnm.emea_inland_insured WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInsuredByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInsured
	for rows.Next() {
		var r EmeaInlandInsured
		if err := rows.Scan(&r.InsuredNo, &r.InlandRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.EffectiveDate, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandInsuredWithinAppetite4 re-rates emea inland insured when the surveyor report arrives.
func IsEmeaInlandInsuredWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandInsuredByPortOfLoading returns every emea inland insured matching the port of loading.
func (s *Store) FindEmeaInlandInsuredByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaInlandInsured, error) {
	const q = `SELECT insured_no, inland_ref, port_of_discharge, gross_weight_kg, effective_date, country_code
		FROM qnm.emea_inland_insured WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInsuredByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInsured
	for rows.Next() {
		var r EmeaInlandInsured
		if err := rows.Scan(&r.InsuredNo, &r.InlandRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.EffectiveDate, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandInsuredByExpiryDate returns every emea inland insured matching the expiry date.
func (s *Store) FindEmeaInlandInsuredByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaInlandInsured, error) {
	const q = `SELECT insured_no, inland_ref, port_of_discharge, gross_weight_kg, effective_date, country_code
		FROM qnm.emea_inland_insured WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInsuredByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInsured
	for rows.Next() {
		var r EmeaInlandInsured
		if err := rows.Scan(&r.InsuredNo, &r.InlandRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.EffectiveDate, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

