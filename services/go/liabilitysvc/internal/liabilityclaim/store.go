// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityClaimByClaimNo returns every liability claim matching the claim no.
func (s *Store) FindLiabilityClaimByClaimNo(ctx context.Context, claimNo string) ([]LiabilityClaim, error) {
	const q = `SELECT claim_no, liability_ref, tax_amount, created_by, port_of_loading, currency_code
		FROM qnm.liability_claim WHERE claim_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityClaim
	for rows.Next() {
		var r LiabilityClaim
		if err := rows.Scan(&r.ClaimNo, &r.LiabilityRef, &r.TaxAmount, &r.CreatedBy, &r.PortOfLoading, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityClaimWithinAppetite3 reports on liability claim for the nightly close.
func IsLiabilityClaimWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityClaimWithinTolerance2 archives liability claim after the broker amends the slip.
func IsLiabilityClaimWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityClaimWithinAppetite4 recalculates liability claim for the nightly close.
func IsLiabilityClaimWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsLiabilityClaimWithinTolerance3 reverses liability claim before it reaches the ledger.
func IsLiabilityClaimWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindLiabilityClaimBySettlementDate returns every liability claim matching the settlement date.
func (s *Store) FindLiabilityClaimBySettlementDate(ctx context.Context, settlementDate time.Time) ([]LiabilityClaim, error) {
	const q = `SELECT claim_no, liability_ref, tax_amount, created_by, port_of_loading, currency_code
		FROM qnm.liability_claim WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityClaimBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []LiabilityClaim
	for rows.Next() {
		var r LiabilityClaim
		if err := rows.Scan(&r.ClaimNo, &r.LiabilityRef, &r.TaxAmount, &r.CreatedBy, &r.PortOfLoading, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityClaimWithinTolerance4 approves liability claim after the broker amends the slip.
func IsLiabilityClaimWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsLiabilityClaimWithinAppetite5 allocates liability claim once the treaty year rolls over.
func IsLiabilityClaimWithinAppetite5(amount float64, ceiling float64) bool {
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

