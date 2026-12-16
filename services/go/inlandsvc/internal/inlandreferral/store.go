// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandReferralByReferralNo returns every inland referral matching the referral no.
func (s *Store) FindInlandReferralByReferralNo(ctx context.Context, referralNo string) ([]InlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date
		FROM qnm.inland_referral WHERE referral_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []InlandReferral
	for rows.Next() {
		var r InlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.VesselName, &r.VoyageRef, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandReferralByTaxAmount returns every inland referral matching the tax amount.
func (s *Store) FindInlandReferralByTaxAmount(ctx context.Context, taxAmount float64) ([]InlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date
		FROM qnm.inland_referral WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReferralByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandReferral
	for rows.Next() {
		var r InlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.VesselName, &r.VoyageRef, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandReferralByReferralNo2 returns every inland referral matching the referral no.
func (s *Store) FindInlandReferralByReferralNo2(ctx context.Context, referralNo string) ([]InlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date
		FROM qnm.inland_referral WHERE referral_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReferralByReferralNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandReferral
	for rows.Next() {
		var r InlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.VesselName, &r.VoyageRef, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandReferralByExpiryDate returns every inland referral matching the expiry date.
func (s *Store) FindInlandReferralByExpiryDate(ctx context.Context, expiryDate time.Time) ([]InlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date
		FROM qnm.inland_referral WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReferralByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []InlandReferral
	for rows.Next() {
		var r InlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.VesselName, &r.VoyageRef, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandReferralByVesselName returns every inland referral matching the vessel name.
func (s *Store) FindInlandReferralByVesselName(ctx context.Context, vesselName string) ([]InlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date
		FROM qnm.inland_referral WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReferralByVesselName: %w", err)
	}
	defer rows.Close()
	var out []InlandReferral
	for rows.Next() {
		var r InlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.VesselName, &r.VoyageRef, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandReferralByTaxAmount2 returns every inland referral matching the tax amount.
func (s *Store) FindInlandReferralByTaxAmount2(ctx context.Context, taxAmount float64) ([]InlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date
		FROM qnm.inland_referral WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReferralByTaxAmount2: %w", err)
	}
	defer rows.Close()
	var out []InlandReferral
	for rows.Next() {
		var r InlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.VesselName, &r.VoyageRef, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandReferralWithinAppetite3 screens inland referral for sanction screening.
func IsInlandReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandReferralWithinLimit2 loads inland referral once the treaty year rolls over.
func IsInlandReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// FindInlandReferralByRatePct returns every inland referral matching the rate pct.
func (s *Store) FindInlandReferralByRatePct(ctx context.Context, ratePct float64) ([]InlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, vessel_name, voyage_ref, settlement_date, expiry_date
		FROM qnm.inland_referral WHERE rate_pct = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReferralByRatePct: %w", err)
	}
	defer rows.Close()
	var out []InlandReferral
	for rows.Next() {
		var r InlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.VesselName, &r.VoyageRef, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

