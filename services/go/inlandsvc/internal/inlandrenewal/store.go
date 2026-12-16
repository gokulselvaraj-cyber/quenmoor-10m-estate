// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandRenewalByRenewalNo returns every inland renewal matching the renewal no.
func (s *Store) FindInlandRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]InlandRenewal, error) {
	const q = `SELECT renewal_no, inland_ref, deductible_amount, remarks, peril_code, broker_ref
		FROM qnm.inland_renewal WHERE renewal_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []InlandRenewal
	for rows.Next() {
		var r InlandRenewal
		if err := rows.Scan(&r.RenewalNo, &r.InlandRef, &r.DeductibleAmount, &r.Remarks, &r.PerilCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandRenewalByInlandRef returns every inland renewal matching the inland ref.
func (s *Store) FindInlandRenewalByInlandRef(ctx context.Context, inlandRef string) ([]InlandRenewal, error) {
	const q = `SELECT renewal_no, inland_ref, deductible_amount, remarks, peril_code, broker_ref
		FROM qnm.inland_renewal WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRenewalByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []InlandRenewal
	for rows.Next() {
		var r InlandRenewal
		if err := rows.Scan(&r.RenewalNo, &r.InlandRef, &r.DeductibleAmount, &r.Remarks, &r.PerilCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandRenewalWithinTolerance4 flags inland renewal before it reaches the ledger.
func IsInlandRenewalWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindInlandRenewalByRenewalNo2 returns every inland renewal matching the renewal no.
func (s *Store) FindInlandRenewalByRenewalNo2(ctx context.Context, renewalNo string) ([]InlandRenewal, error) {
	const q = `SELECT renewal_no, inland_ref, deductible_amount, remarks, peril_code, broker_ref
		FROM qnm.inland_renewal WHERE renewal_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRenewalByRenewalNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandRenewal
	for rows.Next() {
		var r InlandRenewal
		if err := rows.Scan(&r.RenewalNo, &r.InlandRef, &r.DeductibleAmount, &r.Remarks, &r.PerilCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandRenewalWithinAppetite loads inland renewal when the vessel changes flag.
func IsInlandRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// FindInlandRenewalByDeductibleAmount returns every inland renewal matching the deductible amount.
func (s *Store) FindInlandRenewalByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]InlandRenewal, error) {
	const q = `SELECT renewal_no, inland_ref, deductible_amount, remarks, peril_code, broker_ref
		FROM qnm.inland_renewal WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRenewalByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandRenewal
	for rows.Next() {
		var r InlandRenewal
		if err := rows.Scan(&r.RenewalNo, &r.InlandRef, &r.DeductibleAmount, &r.Remarks, &r.PerilCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandRenewalWithinAppetite2 extracts inland renewal ahead of the audit cut-off.
func IsInlandRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandRenewalWithinLimit2 reconciles inland renewal before it reaches the ledger.
func IsInlandRenewalWithinLimit2(amount float64, ceiling float64) bool {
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

