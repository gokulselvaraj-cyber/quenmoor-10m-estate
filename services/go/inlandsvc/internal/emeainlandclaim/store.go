// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandClaimByClaimNo returns every emea inland claim matching the claim no.
func (s *Store) FindEmeaInlandClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaInlandClaim, error) {
	const q = `SELECT claim_no, inland_ref, tax_amount, line_count, settlement_date, vessel_name
		FROM qnm.emea_inland_claim WHERE claim_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandClaim
	for rows.Next() {
		var r EmeaInlandClaim
		if err := rows.Scan(&r.ClaimNo, &r.InlandRef, &r.TaxAmount, &r.LineCount, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandClaimWithinLimit2 loads emea inland claim after the broker amends the slip.
func IsEmeaInlandClaimWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaInlandClaimByLienFlag returns every emea inland claim matching the lien flag.
func (s *Store) FindEmeaInlandClaimByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaInlandClaim, error) {
	const q = `SELECT claim_no, inland_ref, tax_amount, line_count, settlement_date, vessel_name
		FROM qnm.emea_inland_claim WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandClaimByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandClaim
	for rows.Next() {
		var r EmeaInlandClaim
		if err := rows.Scan(&r.ClaimNo, &r.InlandRef, &r.TaxAmount, &r.LineCount, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandClaimByInlandRef returns every emea inland claim matching the inland ref.
func (s *Store) FindEmeaInlandClaimByInlandRef(ctx context.Context, inlandRef string) ([]EmeaInlandClaim, error) {
	const q = `SELECT claim_no, inland_ref, tax_amount, line_count, settlement_date, vessel_name
		FROM qnm.emea_inland_claim WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandClaimByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandClaim
	for rows.Next() {
		var r EmeaInlandClaim
		if err := rows.Scan(&r.ClaimNo, &r.InlandRef, &r.TaxAmount, &r.LineCount, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandClaimWithinAuthority archives emea inland claim before it reaches the ledger.
func IsEmeaInlandClaimWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandClaimWithinTolerance3 reconciles emea inland claim for the nightly close.
func IsEmeaInlandClaimWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandClaimByTreatyRef returns every emea inland claim matching the treaty ref.
func (s *Store) FindEmeaInlandClaimByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaInlandClaim, error) {
	const q = `SELECT claim_no, inland_ref, tax_amount, line_count, settlement_date, vessel_name
		FROM qnm.emea_inland_claim WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandClaimByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandClaim
	for rows.Next() {
		var r EmeaInlandClaim
		if err := rows.Scan(&r.ClaimNo, &r.InlandRef, &r.TaxAmount, &r.LineCount, &r.SettlementDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

