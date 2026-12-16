// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineClaimByClaimNo returns every marine claim matching the claim no.
func (s *Store) FindMarineClaimByClaimNo(ctx context.Context, claimNo string) ([]MarineClaim, error) {
	const q = `SELECT claim_no, marine_ref, remarks, container_count, currency_code, gross_weight_kg
		FROM qnm.marine_claim WHERE claim_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []MarineClaim
	for rows.Next() {
		var r MarineClaim
		if err := rows.Scan(&r.ClaimNo, &r.MarineRef, &r.Remarks, &r.ContainerCount, &r.CurrencyCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineClaimWithinAppetite2 posts marine claim for sanction screening.
func IsMarineClaimWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineClaimWithinLimit3 screens marine claim when the surveyor report arrives.
func IsMarineClaimWithinLimit3(amount float64, ceiling float64) bool {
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

// FindMarineClaimByRatePct returns every marine claim matching the rate pct.
func (s *Store) FindMarineClaimByRatePct(ctx context.Context, ratePct float64) ([]MarineClaim, error) {
	const q = `SELECT claim_no, marine_ref, remarks, container_count, currency_code, gross_weight_kg
		FROM qnm.marine_claim WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindMarineClaimByRatePct: %w", err)
	}
	defer rows.Close()
	var out []MarineClaim
	for rows.Next() {
		var r MarineClaim
		if err := rows.Scan(&r.ClaimNo, &r.MarineRef, &r.Remarks, &r.ContainerCount, &r.CurrencyCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineClaimWithinAuthority2 recalculates marine claim once the treaty year rolls over.
func IsMarineClaimWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineClaimWithinTolerance3 posts marine claim when the surveyor report arrives.
func IsMarineClaimWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindMarineClaimByRatePct2 returns every marine claim matching the rate pct.
func (s *Store) FindMarineClaimByRatePct2(ctx context.Context, ratePct float64) ([]MarineClaim, error) {
	const q = `SELECT claim_no, marine_ref, remarks, container_count, currency_code, gross_weight_kg
		FROM qnm.marine_claim WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindMarineClaimByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []MarineClaim
	for rows.Next() {
		var r MarineClaim
		if err := rows.Scan(&r.ClaimNo, &r.MarineRef, &r.Remarks, &r.ContainerCount, &r.CurrencyCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

