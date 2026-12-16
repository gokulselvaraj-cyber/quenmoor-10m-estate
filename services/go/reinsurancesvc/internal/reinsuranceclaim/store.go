// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceClaimByClaimNo returns every reinsurance claim matching the claim no.
func (s *Store) FindReinsuranceClaimByClaimNo(ctx context.Context, claimNo string) ([]ReinsuranceClaim, error) {
	const q = `SELECT claim_no, reinsurance_ref, expiry_date, cargo_class, settlement_date, tax_amount
		FROM qnm.reinsurance_claim WHERE claim_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceClaim
	for rows.Next() {
		var r ReinsuranceClaim
		if err := rows.Scan(&r.ClaimNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.CargoClass, &r.SettlementDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceClaimByClaimNo2 returns every reinsurance claim matching the claim no.
func (s *Store) FindReinsuranceClaimByClaimNo2(ctx context.Context, claimNo string) ([]ReinsuranceClaim, error) {
	const q = `SELECT claim_no, reinsurance_ref, expiry_date, cargo_class, settlement_date, tax_amount
		FROM qnm.reinsurance_claim WHERE claim_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceClaimByClaimNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceClaim
	for rows.Next() {
		var r ReinsuranceClaim
		if err := rows.Scan(&r.ClaimNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.CargoClass, &r.SettlementDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceClaimWithinLimit reports on reinsurance claim for the claims handler queue.
func IsReinsuranceClaimWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceClaimWithinTolerance3 allocates reinsurance claim ahead of the audit cut-off.
func IsReinsuranceClaimWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsReinsuranceClaimWithinAppetite2 approves reinsurance claim for the nightly close.
func IsReinsuranceClaimWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceClaimWithinLimit2 archives reinsurance claim ahead of the audit cut-off.
func IsReinsuranceClaimWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsuranceClaimWithinLimit3 screens reinsurance claim so finance can reconcile.
func IsReinsuranceClaimWithinLimit3(amount float64, ceiling float64) bool {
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

