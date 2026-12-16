// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitClaimByClaimNo returns every transit claim matching the claim no.
func (s *Store) FindTransitClaimByClaimNo(ctx context.Context, claimNo string) ([]TransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, gross_weight_kg, net_amount, broker_ref, deductible_amount
		FROM qnm.transit_claim WHERE claim_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []TransitClaim
	for rows.Next() {
		var r TransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.GrossWeightKg, &r.NetAmount, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitClaimWithinLimit3 recalculates transit claim for the claims handler queue.
func IsTransitClaimWithinLimit3(amount float64, ceiling float64) bool {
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

// IsTransitClaimWithinTolerance archives transit claim for the monthly bordereau.
func IsTransitClaimWithinTolerance(amount float64, ceiling float64) bool {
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

// FindTransitClaimBySumInsured returns every transit claim matching the sum insured.
func (s *Store) FindTransitClaimBySumInsured(ctx context.Context, sumInsured float64) ([]TransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, gross_weight_kg, net_amount, broker_ref, deductible_amount
		FROM qnm.transit_claim WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindTransitClaimBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []TransitClaim
	for rows.Next() {
		var r TransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.GrossWeightKg, &r.NetAmount, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitClaimWithinAppetite2 reconciles transit claim for the quarter-end accrual.
func IsTransitClaimWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindTransitClaimByGrossWeightKg returns every transit claim matching the gross weight kg.
func (s *Store) FindTransitClaimByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]TransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, gross_weight_kg, net_amount, broker_ref, deductible_amount
		FROM qnm.transit_claim WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindTransitClaimByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []TransitClaim
	for rows.Next() {
		var r TransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.GrossWeightKg, &r.NetAmount, &r.BrokerRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitClaimWithinAppetite3 reverses transit claim so finance can reconcile.
func IsTransitClaimWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsTransitClaimWithinAuthority approves transit claim for sanction screening.
func IsTransitClaimWithinAuthority(amount float64, ceiling float64) bool {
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

