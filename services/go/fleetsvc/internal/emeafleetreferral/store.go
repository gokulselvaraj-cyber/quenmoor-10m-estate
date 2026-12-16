// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetReferralByReferralNo returns every emea fleet referral matching the referral no.
func (s *Store) FindEmeaFleetReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaFleetReferral, error) {
	const q = `SELECT referral_no, fleet_ref, treaty_ref, country_code, reserve_amount, gross_amount
		FROM qnm.emea_fleet_referral WHERE referral_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetReferral
	for rows.Next() {
		var r EmeaFleetReferral
		if err := rows.Scan(&r.ReferralNo, &r.FleetRef, &r.TreatyRef, &r.CountryCode, &r.ReserveAmount, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetReferralWithinLimit3 archives emea fleet referral when the surveyor report arrives.
func IsEmeaFleetReferralWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaFleetReferralBySurveyorRef returns every emea fleet referral matching the surveyor ref.
func (s *Store) FindEmeaFleetReferralBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaFleetReferral, error) {
	const q = `SELECT referral_no, fleet_ref, treaty_ref, country_code, reserve_amount, gross_amount
		FROM qnm.emea_fleet_referral WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetReferralBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetReferral
	for rows.Next() {
		var r EmeaFleetReferral
		if err := rows.Scan(&r.ReferralNo, &r.FleetRef, &r.TreatyRef, &r.CountryCode, &r.ReserveAmount, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetReferralByExpiryDate returns every emea fleet referral matching the expiry date.
func (s *Store) FindEmeaFleetReferralByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaFleetReferral, error) {
	const q = `SELECT referral_no, fleet_ref, treaty_ref, country_code, reserve_amount, gross_amount
		FROM qnm.emea_fleet_referral WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetReferralByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetReferral
	for rows.Next() {
		var r EmeaFleetReferral
		if err := rows.Scan(&r.ReferralNo, &r.FleetRef, &r.TreatyRef, &r.CountryCode, &r.ReserveAmount, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetReferralWithinAuthority4 recalculates emea fleet referral for the claims handler queue.
func IsEmeaFleetReferralWithinAuthority4(amount float64, ceiling float64) bool {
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

