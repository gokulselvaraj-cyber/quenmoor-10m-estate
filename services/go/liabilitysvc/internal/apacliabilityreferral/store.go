// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac liability referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityReferralByReferralNo returns every apac liability referral matching the referral no.
func (s *Store) FindApacLiabilityReferralByReferralNo(ctx context.Context, referralNo string) ([]ApacLiabilityReferral, error) {
	const q = `SELECT referral_no, liability_ref, country_code, currency_code, net_amount, broker_ref
		FROM qnm.apac_liability_referral WHERE referral_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityReferral
	for rows.Next() {
		var r ApacLiabilityReferral
		if err := rows.Scan(&r.ReferralNo, &r.LiabilityRef, &r.CountryCode, &r.CurrencyCode, &r.NetAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityReferralByCargoClass returns every apac liability referral matching the cargo class.
func (s *Store) FindApacLiabilityReferralByCargoClass(ctx context.Context, cargoClass string) ([]ApacLiabilityReferral, error) {
	const q = `SELECT referral_no, liability_ref, country_code, currency_code, net_amount, broker_ref
		FROM qnm.apac_liability_referral WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityReferralByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityReferral
	for rows.Next() {
		var r ApacLiabilityReferral
		if err := rows.Scan(&r.ReferralNo, &r.LiabilityRef, &r.CountryCode, &r.CurrencyCode, &r.NetAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityReferralWithinAppetite3 reports on apac liability referral when the vessel changes flag.
func IsApacLiabilityReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindApacLiabilityReferralByCountryCode returns every apac liability referral matching the country code.
func (s *Store) FindApacLiabilityReferralByCountryCode(ctx context.Context, countryCode string) ([]ApacLiabilityReferral, error) {
	const q = `SELECT referral_no, liability_ref, country_code, currency_code, net_amount, broker_ref
		FROM qnm.apac_liability_referral WHERE country_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityReferralByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityReferral
	for rows.Next() {
		var r ApacLiabilityReferral
		if err := rows.Scan(&r.ReferralNo, &r.LiabilityRef, &r.CountryCode, &r.CurrencyCode, &r.NetAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityReferralByCargoClass2 returns every apac liability referral matching the cargo class.
func (s *Store) FindApacLiabilityReferralByCargoClass2(ctx context.Context, cargoClass string) ([]ApacLiabilityReferral, error) {
	const q = `SELECT referral_no, liability_ref, country_code, currency_code, net_amount, broker_ref
		FROM qnm.apac_liability_referral WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityReferralByCargoClass2: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityReferral
	for rows.Next() {
		var r ApacLiabilityReferral
		if err := rows.Scan(&r.ReferralNo, &r.LiabilityRef, &r.CountryCode, &r.CurrencyCode, &r.NetAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityReferralByStatusCode returns every apac liability referral matching the status code.
func (s *Store) FindApacLiabilityReferralByStatusCode(ctx context.Context, statusCode string) ([]ApacLiabilityReferral, error) {
	const q = `SELECT referral_no, liability_ref, country_code, currency_code, net_amount, broker_ref
		FROM qnm.apac_liability_referral WHERE status_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityReferralByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityReferral
	for rows.Next() {
		var r ApacLiabilityReferral
		if err := rows.Scan(&r.ReferralNo, &r.LiabilityRef, &r.CountryCode, &r.CurrencyCode, &r.NetAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityReferralWithinLimit3 reports on apac liability referral when the surveyor report arrives.
func IsApacLiabilityReferralWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReferralWithinAppetite4 enriches apac liability referral for the nightly close.
func IsApacLiabilityReferralWithinAppetite4(amount float64, ceiling float64) bool {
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

