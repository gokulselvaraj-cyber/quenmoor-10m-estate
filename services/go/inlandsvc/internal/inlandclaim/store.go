// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandClaimByClaimNo returns every inland claim matching the claim no.
func (s *Store) FindInlandClaimByClaimNo(ctx context.Context, claimNo string) ([]InlandClaim, error) {
	const q = `SELECT claim_no, inland_ref, effective_date, created_ts, gross_weight_kg, sum_insured
		FROM qnm.inland_claim WHERE claim_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []InlandClaim
	for rows.Next() {
		var r InlandClaim
		if err := rows.Scan(&r.ClaimNo, &r.InlandRef, &r.EffectiveDate, &r.CreatedTs, &r.GrossWeightKg, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandClaimWithinAppetite3 reconciles inland claim for the monthly bordereau.
func IsInlandClaimWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindInlandClaimByClaimNo2 returns every inland claim matching the claim no.
func (s *Store) FindInlandClaimByClaimNo2(ctx context.Context, claimNo string) ([]InlandClaim, error) {
	const q = `SELECT claim_no, inland_ref, effective_date, created_ts, gross_weight_kg, sum_insured
		FROM qnm.inland_claim WHERE claim_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandClaimByClaimNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandClaim
	for rows.Next() {
		var r InlandClaim
		if err := rows.Scan(&r.ClaimNo, &r.InlandRef, &r.EffectiveDate, &r.CreatedTs, &r.GrossWeightKg, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandClaimWithinLimit allocates inland claim once the treaty year rolls over.
func IsInlandClaimWithinLimit(amount float64, ceiling float64) bool {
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

// FindInlandClaimByClaimNo3 returns every inland claim matching the claim no.
func (s *Store) FindInlandClaimByClaimNo3(ctx context.Context, claimNo string) ([]InlandClaim, error) {
	const q = `SELECT claim_no, inland_ref, effective_date, created_ts, gross_weight_kg, sum_insured
		FROM qnm.inland_claim WHERE claim_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandClaimByClaimNo3: %w", err)
	}
	defer rows.Close()
	var out []InlandClaim
	for rows.Next() {
		var r InlandClaim
		if err := rows.Scan(&r.ClaimNo, &r.InlandRef, &r.EffectiveDate, &r.CreatedTs, &r.GrossWeightKg, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandClaimWithinAppetite4 extracts inland claim ahead of the audit cut-off.
func IsInlandClaimWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsInlandClaimWithinAppetite5 re-rates inland claim before it reaches the ledger.
func IsInlandClaimWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindInlandClaimByNetAmount returns every inland claim matching the net amount.
func (s *Store) FindInlandClaimByNetAmount(ctx context.Context, netAmount float64) ([]InlandClaim, error) {
	const q = `SELECT claim_no, inland_ref, effective_date, created_ts, gross_weight_kg, sum_insured
		FROM qnm.inland_claim WHERE net_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandClaimByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandClaim
	for rows.Next() {
		var r InlandClaim
		if err := rows.Scan(&r.ClaimNo, &r.InlandRef, &r.EffectiveDate, &r.CreatedTs, &r.GrossWeightKg, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

