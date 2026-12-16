// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandRenewalByRenewalNo returns every emea inland renewal matching the renewal no.
func (s *Store) FindEmeaInlandRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaInlandRenewal, error) {
	const q = `SELECT renewal_no, inland_ref, tax_amount, created_by, cancelled_flag, port_of_loading
		FROM qnm.emea_inland_renewal WHERE renewal_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRenewal
	for rows.Next() {
		var r EmeaInlandRenewal
		if err := rows.Scan(&r.RenewalNo, &r.InlandRef, &r.TaxAmount, &r.CreatedBy, &r.CancelledFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandRenewalByTaxAmount returns every emea inland renewal matching the tax amount.
func (s *Store) FindEmeaInlandRenewalByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaInlandRenewal, error) {
	const q = `SELECT renewal_no, inland_ref, tax_amount, created_by, cancelled_flag, port_of_loading
		FROM qnm.emea_inland_renewal WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRenewalByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRenewal
	for rows.Next() {
		var r EmeaInlandRenewal
		if err := rows.Scan(&r.RenewalNo, &r.InlandRef, &r.TaxAmount, &r.CreatedBy, &r.CancelledFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandRenewalWithinLimit2 loads emea inland renewal for the quarter-end accrual.
func IsEmeaInlandRenewalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRenewalWithinAuthority2 reconciles emea inland renewal for the claims handler queue.
func IsEmeaInlandRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRenewalWithinAuthority3 allocates emea inland renewal for the nightly close.
func IsEmeaInlandRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

