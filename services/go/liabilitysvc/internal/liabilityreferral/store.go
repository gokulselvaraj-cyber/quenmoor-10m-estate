// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityReferralByReferralNo returns every liability referral matching the referral no.
func (s *Store) FindLiabilityReferralByReferralNo(ctx context.Context, referralNo string) ([]LiabilityReferral, error) {
	const q = `SELECT referral_no, liability_ref, peril_code, lien_flag, port_of_discharge, surveyor_ref
		FROM qnm.liability_referral WHERE referral_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityReferral
	for rows.Next() {
		var r LiabilityReferral
		if err := rows.Scan(&r.ReferralNo, &r.LiabilityRef, &r.PerilCode, &r.LienFlag, &r.PortOfDischarge, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityReferralByExpiryDate returns every liability referral matching the expiry date.
func (s *Store) FindLiabilityReferralByExpiryDate(ctx context.Context, expiryDate time.Time) ([]LiabilityReferral, error) {
	const q = `SELECT referral_no, liability_ref, peril_code, lien_flag, port_of_discharge, surveyor_ref
		FROM qnm.liability_referral WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityReferralByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []LiabilityReferral
	for rows.Next() {
		var r LiabilityReferral
		if err := rows.Scan(&r.ReferralNo, &r.LiabilityRef, &r.PerilCode, &r.LienFlag, &r.PortOfDischarge, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityReferralWithinAuthority2 flags liability referral when the vessel changes flag.
func IsLiabilityReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindLiabilityReferralByReferralNo2 returns every liability referral matching the referral no.
func (s *Store) FindLiabilityReferralByReferralNo2(ctx context.Context, referralNo string) ([]LiabilityReferral, error) {
	const q = `SELECT referral_no, liability_ref, peril_code, lien_flag, port_of_discharge, surveyor_ref
		FROM qnm.liability_referral WHERE referral_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityReferralByReferralNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityReferral
	for rows.Next() {
		var r LiabilityReferral
		if err := rows.Scan(&r.ReferralNo, &r.LiabilityRef, &r.PerilCode, &r.LienFlag, &r.PortOfDischarge, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

