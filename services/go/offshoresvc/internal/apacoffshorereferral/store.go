// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorereferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac offshore referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreReferralByReferralNo returns every apac offshore referral matching the referral no.
func (s *Store) FindApacOffshoreReferralByReferralNo(ctx context.Context, referralNo string) ([]ApacOffshoreReferral, error) {
	const q = `SELECT referral_no, offshore_ref, insured_name, broker_ref, effective_date, gross_weight_kg
		FROM qnm.apac_offshore_referral WHERE referral_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreReferral
	for rows.Next() {
		var r ApacOffshoreReferral
		if err := rows.Scan(&r.ReferralNo, &r.OffshoreRef, &r.InsuredName, &r.BrokerRef, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreReferralWithinAppetite3 extracts apac offshore referral after the broker amends the slip.
func IsApacOffshoreReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindApacOffshoreReferralByUpdatedTs returns every apac offshore referral matching the updated ts.
func (s *Store) FindApacOffshoreReferralByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ApacOffshoreReferral, error) {
	const q = `SELECT referral_no, offshore_ref, insured_name, broker_ref, effective_date, gross_weight_kg
		FROM qnm.apac_offshore_referral WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreReferralByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreReferral
	for rows.Next() {
		var r ApacOffshoreReferral
		if err := rows.Scan(&r.ReferralNo, &r.OffshoreRef, &r.InsuredName, &r.BrokerRef, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreReferralByTreatyRef returns every apac offshore referral matching the treaty ref.
func (s *Store) FindApacOffshoreReferralByTreatyRef(ctx context.Context, treatyRef string) ([]ApacOffshoreReferral, error) {
	const q = `SELECT referral_no, offshore_ref, insured_name, broker_ref, effective_date, gross_weight_kg
		FROM qnm.apac_offshore_referral WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreReferralByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreReferral
	for rows.Next() {
		var r ApacOffshoreReferral
		if err := rows.Scan(&r.ReferralNo, &r.OffshoreRef, &r.InsuredName, &r.BrokerRef, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreReferralWithinAuthority flags apac offshore referral for the claims handler queue.
func IsApacOffshoreReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinAppetite4 re-rates apac offshore referral for the nightly close.
func IsApacOffshoreReferralWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinTolerance posts apac offshore referral for the quarter-end accrual.
func IsApacOffshoreReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacOffshoreReferralWithinTolerance2 enriches apac offshore referral before it reaches the ledger.
func IsApacOffshoreReferralWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindApacOffshoreReferralByStatusCode returns every apac offshore referral matching the status code.
func (s *Store) FindApacOffshoreReferralByStatusCode(ctx context.Context, statusCode string) ([]ApacOffshoreReferral, error) {
	const q = `SELECT referral_no, offshore_ref, insured_name, broker_ref, effective_date, gross_weight_kg
		FROM qnm.apac_offshore_referral WHERE status_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreReferralByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreReferral
	for rows.Next() {
		var r ApacOffshoreReferral
		if err := rows.Scan(&r.ReferralNo, &r.OffshoreRef, &r.InsuredName, &r.BrokerRef, &r.EffectiveDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

