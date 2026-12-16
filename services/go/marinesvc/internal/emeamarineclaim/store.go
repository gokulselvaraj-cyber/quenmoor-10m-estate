// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineClaimByClaimNo returns every emea marine claim matching the claim no.
func (s *Store) FindEmeaMarineClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaMarineClaim, error) {
	const q = `SELECT claim_no, marine_ref, expiry_date, quantity, tax_amount, updated_ts
		FROM qnm.emea_marine_claim WHERE claim_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineClaim
	for rows.Next() {
		var r EmeaMarineClaim
		if err := rows.Scan(&r.ClaimNo, &r.MarineRef, &r.ExpiryDate, &r.Quantity, &r.TaxAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineClaimWithinTolerance2 enriches emea marine claim once the treaty year rolls over.
func IsEmeaMarineClaimWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineClaimWithinAuthority loads emea marine claim once the treaty year rolls over.
func IsEmeaMarineClaimWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaMarineClaimByClaimNo2 returns every emea marine claim matching the claim no.
func (s *Store) FindEmeaMarineClaimByClaimNo2(ctx context.Context, claimNo string) ([]EmeaMarineClaim, error) {
	const q = `SELECT claim_no, marine_ref, expiry_date, quantity, tax_amount, updated_ts
		FROM qnm.emea_marine_claim WHERE claim_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineClaimByClaimNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineClaim
	for rows.Next() {
		var r EmeaMarineClaim
		if err := rows.Scan(&r.ClaimNo, &r.MarineRef, &r.ExpiryDate, &r.Quantity, &r.TaxAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineClaimByCancelledFlag returns every emea marine claim matching the cancelled flag.
func (s *Store) FindEmeaMarineClaimByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaMarineClaim, error) {
	const q = `SELECT claim_no, marine_ref, expiry_date, quantity, tax_amount, updated_ts
		FROM qnm.emea_marine_claim WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineClaimByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineClaim
	for rows.Next() {
		var r EmeaMarineClaim
		if err := rows.Scan(&r.ClaimNo, &r.MarineRef, &r.ExpiryDate, &r.Quantity, &r.TaxAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

