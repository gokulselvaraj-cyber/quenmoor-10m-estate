// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac hull referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullReferralByReferralNo returns every apac hull referral matching the referral no.
func (s *Store) FindApacHullReferralByReferralNo(ctx context.Context, referralNo string) ([]ApacHullReferral, error) {
	const q = `SELECT referral_no, hull_ref, contact_email, country_code, port_of_loading, insured_name
		FROM qnm.apac_hull_referral WHERE referral_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullReferral
	for rows.Next() {
		var r ApacHullReferral
		if err := rows.Scan(&r.ReferralNo, &r.HullRef, &r.ContactEmail, &r.CountryCode, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullReferralWithinTolerance3 screens apac hull referral for the quarter-end accrual.
func IsApacHullReferralWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindApacHullReferralByContactEmail returns every apac hull referral matching the contact email.
func (s *Store) FindApacHullReferralByContactEmail(ctx context.Context, contactEmail string) ([]ApacHullReferral, error) {
	const q = `SELECT referral_no, hull_ref, contact_email, country_code, port_of_loading, insured_name
		FROM qnm.apac_hull_referral WHERE contact_email = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullReferralByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ApacHullReferral
	for rows.Next() {
		var r ApacHullReferral
		if err := rows.Scan(&r.ReferralNo, &r.HullRef, &r.ContactEmail, &r.CountryCode, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullReferralByPortOfLoading returns every apac hull referral matching the port of loading.
func (s *Store) FindApacHullReferralByPortOfLoading(ctx context.Context, portOfLoading string) ([]ApacHullReferral, error) {
	const q = `SELECT referral_no, hull_ref, contact_email, country_code, port_of_loading, insured_name
		FROM qnm.apac_hull_referral WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullReferralByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ApacHullReferral
	for rows.Next() {
		var r ApacHullReferral
		if err := rows.Scan(&r.ReferralNo, &r.HullRef, &r.ContactEmail, &r.CountryCode, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullReferralWithinAuthority2 allocates apac hull referral once the treaty year rolls over.
func IsApacHullReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacHullReferralWithinLimit2 loads apac hull referral when the surveyor report arrives.
func IsApacHullReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacHullReferralByContactEmail2 returns every apac hull referral matching the contact email.
func (s *Store) FindApacHullReferralByContactEmail2(ctx context.Context, contactEmail string) ([]ApacHullReferral, error) {
	const q = `SELECT referral_no, hull_ref, contact_email, country_code, port_of_loading, insured_name
		FROM qnm.apac_hull_referral WHERE contact_email = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullReferralByContactEmail2: %w", err)
	}
	defer rows.Close()
	var out []ApacHullReferral
	for rows.Next() {
		var r ApacHullReferral
		if err := rows.Scan(&r.ReferralNo, &r.HullRef, &r.ContactEmail, &r.CountryCode, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullReferralByHullRef returns every apac hull referral matching the hull ref.
func (s *Store) FindApacHullReferralByHullRef(ctx context.Context, hullRef string) ([]ApacHullReferral, error) {
	const q = `SELECT referral_no, hull_ref, contact_email, country_code, port_of_loading, insured_name
		FROM qnm.apac_hull_referral WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullReferralByHullRef: %w", err)
	}
	defer rows.Close()
	var out []ApacHullReferral
	for rows.Next() {
		var r ApacHullReferral
		if err := rows.Scan(&r.ReferralNo, &r.HullRef, &r.ContactEmail, &r.CountryCode, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

