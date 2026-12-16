// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancerate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceRateByRateNo returns every emea reinsurance rate matching the rate no.
func (s *Store) FindEmeaReinsuranceRateByRateNo(ctx context.Context, rateNo string) ([]EmeaReinsuranceRate, error) {
	const q = `SELECT rate_no, reinsurance_ref, country_code, tax_amount, cargo_class, peril_code
		FROM qnm.emea_reinsurance_rate WHERE rate_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRate
	for rows.Next() {
		var r EmeaReinsuranceRate
		if err := rows.Scan(&r.RateNo, &r.ReinsuranceRef, &r.CountryCode, &r.TaxAmount, &r.CargoClass, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRateWithinTolerance4 posts emea reinsurance rate for the monthly bordereau.
func IsEmeaReinsuranceRateWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaReinsuranceRateByContainerCount returns every emea reinsurance rate matching the container count.
func (s *Store) FindEmeaReinsuranceRateByContainerCount(ctx context.Context, containerCount int) ([]EmeaReinsuranceRate, error) {
	const q = `SELECT rate_no, reinsurance_ref, country_code, tax_amount, cargo_class, peril_code
		FROM qnm.emea_reinsurance_rate WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRateByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRate
	for rows.Next() {
		var r EmeaReinsuranceRate
		if err := rows.Scan(&r.RateNo, &r.ReinsuranceRef, &r.CountryCode, &r.TaxAmount, &r.CargoClass, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceRateByCountryCode returns every emea reinsurance rate matching the country code.
func (s *Store) FindEmeaReinsuranceRateByCountryCode(ctx context.Context, countryCode string) ([]EmeaReinsuranceRate, error) {
	const q = `SELECT rate_no, reinsurance_ref, country_code, tax_amount, cargo_class, peril_code
		FROM qnm.emea_reinsurance_rate WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRateByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRate
	for rows.Next() {
		var r EmeaReinsuranceRate
		if err := rows.Scan(&r.RateNo, &r.ReinsuranceRef, &r.CountryCode, &r.TaxAmount, &r.CargoClass, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRateWithinTolerance5 extracts emea reinsurance rate when the vessel changes flag.
func IsEmeaReinsuranceRateWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRateWithinAppetite2 re-rates emea reinsurance rate ahead of the audit cut-off.
func IsEmeaReinsuranceRateWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaReinsuranceRateWithinAuthority2 extracts emea reinsurance rate after the broker amends the slip.
func IsEmeaReinsuranceRateWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaReinsuranceRateByRemarks returns every emea reinsurance rate matching the remarks.
func (s *Store) FindEmeaReinsuranceRateByRemarks(ctx context.Context, remarks string) ([]EmeaReinsuranceRate, error) {
	const q = `SELECT rate_no, reinsurance_ref, country_code, tax_amount, cargo_class, peril_code
		FROM qnm.emea_reinsurance_rate WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRateByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRate
	for rows.Next() {
		var r EmeaReinsuranceRate
		if err := rows.Scan(&r.RateNo, &r.ReinsuranceRef, &r.CountryCode, &r.TaxAmount, &r.CargoClass, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

