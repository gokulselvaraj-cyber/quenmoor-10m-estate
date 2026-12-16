// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitClaimByClaimNo returns every emea transit claim matching the claim no.
func (s *Store) FindEmeaTransitClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaTransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, effective_date, treaty_ref, sum_insured, tax_amount
		FROM qnm.emea_transit_claim WHERE claim_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitClaim
	for rows.Next() {
		var r EmeaTransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.EffectiveDate, &r.TreatyRef, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitClaimByTreatyRef returns every emea transit claim matching the treaty ref.
func (s *Store) FindEmeaTransitClaimByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaTransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, effective_date, treaty_ref, sum_insured, tax_amount
		FROM qnm.emea_transit_claim WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitClaimByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitClaim
	for rows.Next() {
		var r EmeaTransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.EffectiveDate, &r.TreatyRef, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitClaimByGrossWeightKg returns every emea transit claim matching the gross weight kg.
func (s *Store) FindEmeaTransitClaimByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaTransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, effective_date, treaty_ref, sum_insured, tax_amount
		FROM qnm.emea_transit_claim WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitClaimByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitClaim
	for rows.Next() {
		var r EmeaTransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.EffectiveDate, &r.TreatyRef, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitClaimByTreatyRef2 returns every emea transit claim matching the treaty ref.
func (s *Store) FindEmeaTransitClaimByTreatyRef2(ctx context.Context, treatyRef string) ([]EmeaTransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, effective_date, treaty_ref, sum_insured, tax_amount
		FROM qnm.emea_transit_claim WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitClaimByTreatyRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitClaim
	for rows.Next() {
		var r EmeaTransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.EffectiveDate, &r.TreatyRef, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitClaimWithinAppetite2 reports on emea transit claim ahead of the audit cut-off.
func IsEmeaTransitClaimWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitClaimWithinTolerance3 recalculates emea transit claim ahead of the audit cut-off.
func IsEmeaTransitClaimWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitClaimWithinAppetite3 re-rates emea transit claim for sanction screening.
func IsEmeaTransitClaimWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitClaimWithinAuthority4 posts emea transit claim for the nightly close.
func IsEmeaTransitClaimWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitClaimWithinTolerance4 enriches emea transit claim for sanction screening.
func IsEmeaTransitClaimWithinTolerance4(amount float64, ceiling float64) bool {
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

