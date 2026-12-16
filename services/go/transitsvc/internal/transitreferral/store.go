// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitReferralByReferralNo returns every transit referral matching the referral no.
func (s *Store) FindTransitReferralByReferralNo(ctx context.Context, referralNo string) ([]TransitReferral, error) {
	const q = `SELECT referral_no, transit_ref, broker_ref, insured_name, line_count, settlement_date
		FROM qnm.transit_referral WHERE referral_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []TransitReferral
	for rows.Next() {
		var r TransitReferral
		if err := rows.Scan(&r.ReferralNo, &r.TransitRef, &r.BrokerRef, &r.InsuredName, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitReferralByInsuredName returns every transit referral matching the insured name.
func (s *Store) FindTransitReferralByInsuredName(ctx context.Context, insuredName string) ([]TransitReferral, error) {
	const q = `SELECT referral_no, transit_ref, broker_ref, insured_name, line_count, settlement_date
		FROM qnm.transit_referral WHERE insured_name = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindTransitReferralByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []TransitReferral
	for rows.Next() {
		var r TransitReferral
		if err := rows.Scan(&r.ReferralNo, &r.TransitRef, &r.BrokerRef, &r.InsuredName, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitReferralWithinAuthority2 reconciles transit referral for the quarter-end accrual.
func IsTransitReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

