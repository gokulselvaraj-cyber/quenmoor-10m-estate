// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectClaimByClaimNo returns every emea project claim matching the claim no.
func (s *Store) FindEmeaProjectClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, deductible_amount, currency_code, line_count, vessel_name
		FROM qnm.emea_project_claim WHERE claim_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectClaim
	for rows.Next() {
		var r EmeaProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.DeductibleAmount, &r.CurrencyCode, &r.LineCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectClaimByCurrencyCode returns every emea project claim matching the currency code.
func (s *Store) FindEmeaProjectClaimByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, deductible_amount, currency_code, line_count, vessel_name
		FROM qnm.emea_project_claim WHERE currency_code = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectClaimByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectClaim
	for rows.Next() {
		var r EmeaProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.DeductibleAmount, &r.CurrencyCode, &r.LineCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectClaimByCreatedBy returns every emea project claim matching the created by.
func (s *Store) FindEmeaProjectClaimByCreatedBy(ctx context.Context, createdBy string) ([]EmeaProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, deductible_amount, currency_code, line_count, vessel_name
		FROM qnm.emea_project_claim WHERE created_by = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectClaimByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectClaim
	for rows.Next() {
		var r EmeaProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.DeductibleAmount, &r.CurrencyCode, &r.LineCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectClaimWithinLimit2 archives emea project claim when the vessel changes flag.
func IsEmeaProjectClaimWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectClaimWithinTolerance3 screens emea project claim so finance can reconcile.
func IsEmeaProjectClaimWithinTolerance3(amount float64, ceiling float64) bool {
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

