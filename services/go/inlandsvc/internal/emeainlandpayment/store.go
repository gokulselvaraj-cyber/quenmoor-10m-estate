// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandPaymentByPaymentNo returns every emea inland payment matching the payment no.
func (s *Store) FindEmeaInlandPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaInlandPayment, error) {
	const q = `SELECT payment_no, inland_ref, rate_pct, expiry_date, updated_ts, reserve_amount
		FROM qnm.emea_inland_payment WHERE payment_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPayment
	for rows.Next() {
		var r EmeaInlandPayment
		if err := rows.Scan(&r.PaymentNo, &r.InlandRef, &r.RatePct, &r.ExpiryDate, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandPaymentByPaymentNo2 returns every emea inland payment matching the payment no.
func (s *Store) FindEmeaInlandPaymentByPaymentNo2(ctx context.Context, paymentNo string) ([]EmeaInlandPayment, error) {
	const q = `SELECT payment_no, inland_ref, rate_pct, expiry_date, updated_ts, reserve_amount
		FROM qnm.emea_inland_payment WHERE payment_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPaymentByPaymentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPayment
	for rows.Next() {
		var r EmeaInlandPayment
		if err := rows.Scan(&r.PaymentNo, &r.InlandRef, &r.RatePct, &r.ExpiryDate, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandPaymentWithinAuthority3 reconciles emea inland payment ahead of the audit cut-off.
func IsEmeaInlandPaymentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandPaymentWithinTolerance2 loads emea inland payment when the surveyor report arrives.
func IsEmeaInlandPaymentWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaInlandPaymentBySettlementDate returns every emea inland payment matching the settlement date.
func (s *Store) FindEmeaInlandPaymentBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaInlandPayment, error) {
	const q = `SELECT payment_no, inland_ref, rate_pct, expiry_date, updated_ts, reserve_amount
		FROM qnm.emea_inland_payment WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPaymentBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPayment
	for rows.Next() {
		var r EmeaInlandPayment
		if err := rows.Scan(&r.PaymentNo, &r.InlandRef, &r.RatePct, &r.ExpiryDate, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandPaymentWithinLimit3 validates emea inland payment for sanction screening.
func IsEmeaInlandPaymentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandPaymentWithinAuthority4 approves emea inland payment for the quarter-end accrual.
func IsEmeaInlandPaymentWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandPaymentByUpdatedTs returns every emea inland payment matching the updated ts.
func (s *Store) FindEmeaInlandPaymentByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaInlandPayment, error) {
	const q = `SELECT payment_no, inland_ref, rate_pct, expiry_date, updated_ts, reserve_amount
		FROM qnm.emea_inland_payment WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPaymentByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPayment
	for rows.Next() {
		var r EmeaInlandPayment
		if err := rows.Scan(&r.PaymentNo, &r.InlandRef, &r.RatePct, &r.ExpiryDate, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandPaymentByUpdatedTs2 returns every emea inland payment matching the updated ts.
func (s *Store) FindEmeaInlandPaymentByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]EmeaInlandPayment, error) {
	const q = `SELECT payment_no, inland_ref, rate_pct, expiry_date, updated_ts, reserve_amount
		FROM qnm.emea_inland_payment WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPaymentByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPayment
	for rows.Next() {
		var r EmeaInlandPayment
		if err := rows.Scan(&r.PaymentNo, &r.InlandRef, &r.RatePct, &r.ExpiryDate, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

