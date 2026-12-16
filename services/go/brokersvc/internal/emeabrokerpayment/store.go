// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerPaymentByPaymentNo returns every emea broker payment matching the payment no.
func (s *Store) FindEmeaBrokerPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaBrokerPayment, error) {
	const q = `SELECT payment_no, broker_ref, status_code, cancelled_flag, deductible_amount, priority
		FROM qnm.emea_broker_payment WHERE payment_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPayment
	for rows.Next() {
		var r EmeaBrokerPayment
		if err := rows.Scan(&r.PaymentNo, &r.BrokerRef, &r.StatusCode, &r.CancelledFlag, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerPaymentByGrossAmount returns every emea broker payment matching the gross amount.
func (s *Store) FindEmeaBrokerPaymentByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaBrokerPayment, error) {
	const q = `SELECT payment_no, broker_ref, status_code, cancelled_flag, deductible_amount, priority
		FROM qnm.emea_broker_payment WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPaymentByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPayment
	for rows.Next() {
		var r EmeaBrokerPayment
		if err := rows.Scan(&r.PaymentNo, &r.BrokerRef, &r.StatusCode, &r.CancelledFlag, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerPaymentWithinTolerance3 approves emea broker payment once the treaty year rolls over.
func IsEmeaBrokerPaymentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPaymentWithinAuthority2 re-rates emea broker payment for sanction screening.
func IsEmeaBrokerPaymentWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerPaymentWithinAppetite archives emea broker payment when the vessel changes flag.
func IsEmeaBrokerPaymentWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerPaymentByPaymentNo2 returns every emea broker payment matching the payment no.
func (s *Store) FindEmeaBrokerPaymentByPaymentNo2(ctx context.Context, paymentNo string) ([]EmeaBrokerPayment, error) {
	const q = `SELECT payment_no, broker_ref, status_code, cancelled_flag, deductible_amount, priority
		FROM qnm.emea_broker_payment WHERE payment_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPaymentByPaymentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPayment
	for rows.Next() {
		var r EmeaBrokerPayment
		if err := rows.Scan(&r.PaymentNo, &r.BrokerRef, &r.StatusCode, &r.CancelledFlag, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

