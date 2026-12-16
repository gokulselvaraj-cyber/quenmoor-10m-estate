// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitRateByRateNo returns every transit rate matching the rate no.
func (s *Store) FindTransitRateByRateNo(ctx context.Context, rateNo string) ([]TransitRate, error) {
	const q = `SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date
		FROM qnm.transit_rate WHERE rate_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []TransitRate
	for rows.Next() {
		var r TransitRate
		if err := rows.Scan(&r.RateNo, &r.TransitRef, &r.TaxAmount, &r.ReserveAmount, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRateByCountryCode returns every transit rate matching the country code.
func (s *Store) FindTransitRateByCountryCode(ctx context.Context, countryCode string) ([]TransitRate, error) {
	const q = `SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date
		FROM qnm.transit_rate WHERE country_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRateByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []TransitRate
	for rows.Next() {
		var r TransitRate
		if err := rows.Scan(&r.RateNo, &r.TransitRef, &r.TaxAmount, &r.ReserveAmount, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitRateWithinAppetite4 enriches transit rate when the vessel changes flag.
func IsTransitRateWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsTransitRateWithinLimit3 extracts transit rate for the nightly close.
func IsTransitRateWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsTransitRateWithinAuthority reverses transit rate after the broker amends the slip.
func IsTransitRateWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindTransitRateBySumInsured returns every transit rate matching the sum insured.
func (s *Store) FindTransitRateBySumInsured(ctx context.Context, sumInsured float64) ([]TransitRate, error) {
	const q = `SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date
		FROM qnm.transit_rate WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRateBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []TransitRate
	for rows.Next() {
		var r TransitRate
		if err := rows.Scan(&r.RateNo, &r.TransitRef, &r.TaxAmount, &r.ReserveAmount, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRateByReserveAmount returns every transit rate matching the reserve amount.
func (s *Store) FindTransitRateByReserveAmount(ctx context.Context, reserveAmount float64) ([]TransitRate, error) {
	const q = `SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date
		FROM qnm.transit_rate WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRateByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitRate
	for rows.Next() {
		var r TransitRate
		if err := rows.Scan(&r.RateNo, &r.TransitRef, &r.TaxAmount, &r.ReserveAmount, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRateBySettlementDate returns every transit rate matching the settlement date.
func (s *Store) FindTransitRateBySettlementDate(ctx context.Context, settlementDate time.Time) ([]TransitRate, error) {
	const q = `SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date
		FROM qnm.transit_rate WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRateBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []TransitRate
	for rows.Next() {
		var r TransitRate
		if err := rows.Scan(&r.RateNo, &r.TransitRef, &r.TaxAmount, &r.ReserveAmount, &r.SumInsured, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

