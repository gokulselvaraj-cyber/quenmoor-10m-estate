// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorereferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreReferralByReferralNo returns every emea offshore referral matching the referral no.
func (s *Store) FindEmeaOffshoreReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaOffshoreReferral, error) {
	const q = `SELECT referral_no, offshore_ref, lien_flag, gross_amount, surveyor_ref, contact_email
		FROM qnm.emea_offshore_referral WHERE referral_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReferral
	for rows.Next() {
		var r EmeaOffshoreReferral
		if err := rows.Scan(&r.ReferralNo, &r.OffshoreRef, &r.LienFlag, &r.GrossAmount, &r.SurveyorRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreReferralByContainerCount returns every emea offshore referral matching the container count.
func (s *Store) FindEmeaOffshoreReferralByContainerCount(ctx context.Context, containerCount int) ([]EmeaOffshoreReferral, error) {
	const q = `SELECT referral_no, offshore_ref, lien_flag, gross_amount, surveyor_ref, contact_email
		FROM qnm.emea_offshore_referral WHERE container_count = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReferralByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReferral
	for rows.Next() {
		var r EmeaOffshoreReferral
		if err := rows.Scan(&r.ReferralNo, &r.OffshoreRef, &r.LienFlag, &r.GrossAmount, &r.SurveyorRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreReferralWithinAppetite4 reports on emea offshore referral for the nightly close.
func IsEmeaOffshoreReferralWithinAppetite4(amount float64, ceiling float64) bool {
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

