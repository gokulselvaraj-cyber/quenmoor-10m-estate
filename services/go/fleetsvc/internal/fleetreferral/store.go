// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetReferralByReferralNo returns every fleet referral matching the referral no.
func (s *Store) FindFleetReferralByReferralNo(ctx context.Context, referralNo string) ([]FleetReferral, error) {
	const q = `SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks
		FROM qnm.fleet_referral WHERE referral_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []FleetReferral
	for rows.Next() {
		var r FleetReferral
		if err := rows.Scan(&r.ReferralNo, &r.FleetRef, &r.CountryCode, &r.TreatyRef, &r.CancelledFlag, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetReferralWithinAppetite reverses fleet referral for the monthly bordereau.
func IsFleetReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetReferralWithinAuthority re-rates fleet referral ahead of the audit cut-off.
func IsFleetReferralWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsFleetReferralWithinAuthority2 enriches fleet referral for sanction screening.
func IsFleetReferralWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindFleetReferralByContactEmail returns every fleet referral matching the contact email.
func (s *Store) FindFleetReferralByContactEmail(ctx context.Context, contactEmail string) ([]FleetReferral, error) {
	const q = `SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks
		FROM qnm.fleet_referral WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReferralByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []FleetReferral
	for rows.Next() {
		var r FleetReferral
		if err := rows.Scan(&r.ReferralNo, &r.FleetRef, &r.CountryCode, &r.TreatyRef, &r.CancelledFlag, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetReferralWithinAppetite2 screens fleet referral when the surveyor report arrives.
func IsFleetReferralWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsFleetReferralWithinAppetite3 enriches fleet referral once the treaty year rolls over.
func IsFleetReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindFleetReferralByBrokerRef returns every fleet referral matching the broker ref.
func (s *Store) FindFleetReferralByBrokerRef(ctx context.Context, brokerRef string) ([]FleetReferral, error) {
	const q = `SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks
		FROM qnm.fleet_referral WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReferralByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []FleetReferral
	for rows.Next() {
		var r FleetReferral
		if err := rows.Scan(&r.ReferralNo, &r.FleetRef, &r.CountryCode, &r.TreatyRef, &r.CancelledFlag, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetReferralByCountryCode returns every fleet referral matching the country code.
func (s *Store) FindFleetReferralByCountryCode(ctx context.Context, countryCode string) ([]FleetReferral, error) {
	const q = `SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks
		FROM qnm.fleet_referral WHERE country_code = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReferralByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []FleetReferral
	for rows.Next() {
		var r FleetReferral
		if err := rows.Scan(&r.ReferralNo, &r.FleetRef, &r.CountryCode, &r.TreatyRef, &r.CancelledFlag, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetReferralByTreatyRef returns every fleet referral matching the treaty ref.
func (s *Store) FindFleetReferralByTreatyRef(ctx context.Context, treatyRef string) ([]FleetReferral, error) {
	const q = `SELECT referral_no, fleet_ref, country_code, treaty_ref, cancelled_flag, remarks
		FROM qnm.fleet_referral WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReferralByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []FleetReferral
	for rows.Next() {
		var r FleetReferral
		if err := rows.Scan(&r.ReferralNo, &r.FleetRef, &r.CountryCode, &r.TreatyRef, &r.CancelledFlag, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

