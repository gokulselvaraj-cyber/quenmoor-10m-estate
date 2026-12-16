// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinereferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineReferralByReferralNo returns every emea marine referral matching the referral no.
func (s *Store) FindEmeaMarineReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaMarineReferral, error) {
	const q = `SELECT referral_no, marine_ref, quantity, broker_ref, vessel_name, deductible_amount
		FROM qnm.emea_marine_referral WHERE referral_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReferral
	for rows.Next() {
		var r EmeaMarineReferral
		if err := rows.Scan(&r.ReferralNo, &r.MarineRef, &r.Quantity, &r.BrokerRef, &r.VesselName, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineReferralByReferralNo2 returns every emea marine referral matching the referral no.
func (s *Store) FindEmeaMarineReferralByReferralNo2(ctx context.Context, referralNo string) ([]EmeaMarineReferral, error) {
	const q = `SELECT referral_no, marine_ref, quantity, broker_ref, vessel_name, deductible_amount
		FROM qnm.emea_marine_referral WHERE referral_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReferralByReferralNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReferral
	for rows.Next() {
		var r EmeaMarineReferral
		if err := rows.Scan(&r.ReferralNo, &r.MarineRef, &r.Quantity, &r.BrokerRef, &r.VesselName, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineReferralByReferralNo3 returns every emea marine referral matching the referral no.
func (s *Store) FindEmeaMarineReferralByReferralNo3(ctx context.Context, referralNo string) ([]EmeaMarineReferral, error) {
	const q = `SELECT referral_no, marine_ref, quantity, broker_ref, vessel_name, deductible_amount
		FROM qnm.emea_marine_referral WHERE referral_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReferralByReferralNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReferral
	for rows.Next() {
		var r EmeaMarineReferral
		if err := rows.Scan(&r.ReferralNo, &r.MarineRef, &r.Quantity, &r.BrokerRef, &r.VesselName, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineReferralWithinAuthority2 validates emea marine referral after the broker amends the slip.
func IsEmeaMarineReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReferralWithinTolerance2 extracts emea marine referral for sanction screening.
func IsEmeaMarineReferralWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineReferralByCountryCode returns every emea marine referral matching the country code.
func (s *Store) FindEmeaMarineReferralByCountryCode(ctx context.Context, countryCode string) ([]EmeaMarineReferral, error) {
	const q = `SELECT referral_no, marine_ref, quantity, broker_ref, vessel_name, deductible_amount
		FROM qnm.emea_marine_referral WHERE country_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReferralByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReferral
	for rows.Next() {
		var r EmeaMarineReferral
		if err := rows.Scan(&r.ReferralNo, &r.MarineRef, &r.Quantity, &r.BrokerRef, &r.VesselName, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

