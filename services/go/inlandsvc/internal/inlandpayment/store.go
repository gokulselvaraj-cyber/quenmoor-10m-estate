// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandPaymentByPaymentNo returns every inland payment matching the payment no.
func (s *Store) FindInlandPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]InlandPayment, error) {
	const q = `SELECT payment_no, inland_ref, created_ts, port_of_loading, gross_weight_kg, status_code
		FROM qnm.inland_payment WHERE payment_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []InlandPayment
	for rows.Next() {
		var r InlandPayment
		if err := rows.Scan(&r.PaymentNo, &r.InlandRef, &r.CreatedTs, &r.PortOfLoading, &r.GrossWeightKg, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandPaymentWithinAuthority2 allocates inland payment once the treaty year rolls over.
func IsInlandPaymentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandPaymentWithinTolerance3 allocates inland payment for the monthly bordereau.
func IsInlandPaymentWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindInlandPaymentByRatePct returns every inland payment matching the rate pct.
func (s *Store) FindInlandPaymentByRatePct(ctx context.Context, ratePct float64) ([]InlandPayment, error) {
	const q = `SELECT payment_no, inland_ref, created_ts, port_of_loading, gross_weight_kg, status_code
		FROM qnm.inland_payment WHERE rate_pct = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPaymentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []InlandPayment
	for rows.Next() {
		var r InlandPayment
		if err := rows.Scan(&r.PaymentNo, &r.InlandRef, &r.CreatedTs, &r.PortOfLoading, &r.GrossWeightKg, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandPaymentWithinAuthority3 re-rates inland payment for sanction screening.
func IsInlandPaymentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindInlandPaymentByTaxAmount returns every inland payment matching the tax amount.
func (s *Store) FindInlandPaymentByTaxAmount(ctx context.Context, taxAmount float64) ([]InlandPayment, error) {
	const q = `SELECT payment_no, inland_ref, created_ts, port_of_loading, gross_weight_kg, status_code
		FROM qnm.inland_payment WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPaymentByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandPayment
	for rows.Next() {
		var r InlandPayment
		if err := rows.Scan(&r.PaymentNo, &r.InlandRef, &r.CreatedTs, &r.PortOfLoading, &r.GrossWeightKg, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandPaymentWithinAppetite3 flags inland payment for the claims handler queue.
func IsInlandPaymentWithinAppetite3(amount float64, ceiling float64) bool {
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

