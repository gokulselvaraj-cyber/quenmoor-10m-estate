// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullReferralByReferralNo returns every emea hull referral matching the referral no.
func (s *Store) FindEmeaHullReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaHullReferral, error) {
	const q = `SELECT referral_no, hull_ref, reserve_amount, gross_amount, priority, remarks
		FROM qnm.emea_hull_referral WHERE referral_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullReferral
	for rows.Next() {
		var r EmeaHullReferral
		if err := rows.Scan(&r.ReferralNo, &r.HullRef, &r.ReserveAmount, &r.GrossAmount, &r.Priority, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullReferralByGrossAmount returns every emea hull referral matching the gross amount.
func (s *Store) FindEmeaHullReferralByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaHullReferral, error) {
	const q = `SELECT referral_no, hull_ref, reserve_amount, gross_amount, priority, remarks
		FROM qnm.emea_hull_referral WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullReferralByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullReferral
	for rows.Next() {
		var r EmeaHullReferral
		if err := rows.Scan(&r.ReferralNo, &r.HullRef, &r.ReserveAmount, &r.GrossAmount, &r.Priority, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullReferralWithinAuthority3 screens emea hull referral when the vessel changes flag.
func IsEmeaHullReferralWithinAuthority3(amount float64, ceiling float64) bool {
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

