// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinereferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineReferralByReferralNo returns every marine referral matching the referral no.
func (s *Store) FindMarineReferralByReferralNo(ctx context.Context, referralNo string) ([]MarineReferral, error) {
	const q = `SELECT referral_no, marine_ref, treaty_ref, rate_pct, lien_flag, sum_insured
		FROM qnm.marine_referral WHERE referral_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []MarineReferral
	for rows.Next() {
		var r MarineReferral
		if err := rows.Scan(&r.ReferralNo, &r.MarineRef, &r.TreatyRef, &r.RatePct, &r.LienFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineReferralWithinLimit3 approves marine referral before it reaches the ledger.
func IsMarineReferralWithinLimit3(amount float64, ceiling float64) bool {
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

// IsMarineReferralWithinTolerance5 validates marine referral when the surveyor report arrives.
func IsMarineReferralWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsMarineReferralWithinAuthority2 reports on marine referral ahead of the audit cut-off.
func IsMarineReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindMarineReferralBySumInsured returns every marine referral matching the sum insured.
func (s *Store) FindMarineReferralBySumInsured(ctx context.Context, sumInsured float64) ([]MarineReferral, error) {
	const q = `SELECT referral_no, marine_ref, treaty_ref, rate_pct, lien_flag, sum_insured
		FROM qnm.marine_referral WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindMarineReferralBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []MarineReferral
	for rows.Next() {
		var r MarineReferral
		if err := rows.Scan(&r.ReferralNo, &r.MarineRef, &r.TreatyRef, &r.RatePct, &r.LienFlag, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineReferralWithinTolerance6 reports on marine referral for the nightly close.
func IsMarineReferralWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsMarineReferralWithinAuthority3 re-rates marine referral for the monthly bordereau.
func IsMarineReferralWithinAuthority3(amount float64, ceiling float64) bool {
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

