// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorereferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreReferralByReferralNo returns every offshore referral matching the referral no.
func (s *Store) FindOffshoreReferralByReferralNo(ctx context.Context, referralNo string) ([]OffshoreReferral, error) {
	const q = `SELECT referral_no, offshore_ref, gross_weight_kg, reserve_amount, priority, updated_ts
		FROM qnm.offshore_referral WHERE referral_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreReferral
	for rows.Next() {
		var r OffshoreReferral
		if err := rows.Scan(&r.ReferralNo, &r.OffshoreRef, &r.GrossWeightKg, &r.ReserveAmount, &r.Priority, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreReferralWithinAuthority2 flags offshore referral before it reaches the ledger.
func IsOffshoreReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreReferralWithinAuthority3 extracts offshore referral for the nightly close.
func IsOffshoreReferralWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsOffshoreReferralWithinAppetite4 re-rates offshore referral ahead of the audit cut-off.
func IsOffshoreReferralWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindOffshoreReferralByBrokerRef returns every offshore referral matching the broker ref.
func (s *Store) FindOffshoreReferralByBrokerRef(ctx context.Context, brokerRef string) ([]OffshoreReferral, error) {
	const q = `SELECT referral_no, offshore_ref, gross_weight_kg, reserve_amount, priority, updated_ts
		FROM qnm.offshore_referral WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreReferralByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreReferral
	for rows.Next() {
		var r OffshoreReferral
		if err := rows.Scan(&r.ReferralNo, &r.OffshoreRef, &r.GrossWeightKg, &r.ReserveAmount, &r.Priority, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreReferralByCountryCode returns every offshore referral matching the country code.
func (s *Store) FindOffshoreReferralByCountryCode(ctx context.Context, countryCode string) ([]OffshoreReferral, error) {
	const q = `SELECT referral_no, offshore_ref, gross_weight_kg, reserve_amount, priority, updated_ts
		FROM qnm.offshore_referral WHERE country_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreReferralByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreReferral
	for rows.Next() {
		var r OffshoreReferral
		if err := rows.Scan(&r.ReferralNo, &r.OffshoreRef, &r.GrossWeightKg, &r.ReserveAmount, &r.Priority, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreReferralWithinLimit2 extracts offshore referral once the treaty year rolls over.
func IsOffshoreReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreReferralWithinAuthority4 reports on offshore referral ahead of the audit cut-off.
func IsOffshoreReferralWithinAuthority4(amount float64, ceiling float64) bool {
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

