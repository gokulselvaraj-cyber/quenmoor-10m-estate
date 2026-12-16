// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinepayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarinePaymentByPaymentNo returns every emea marine payment matching the payment no.
func (s *Store) FindEmeaMarinePaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaMarinePayment, error) {
	const q = `SELECT payment_no, marine_ref, port_of_discharge, reserve_amount, gross_amount, sum_insured
		FROM qnm.emea_marine_payment WHERE payment_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePayment
	for rows.Next() {
		var r EmeaMarinePayment
		if err := rows.Scan(&r.PaymentNo, &r.MarineRef, &r.PortOfDischarge, &r.ReserveAmount, &r.GrossAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarinePaymentBySumInsured returns every emea marine payment matching the sum insured.
func (s *Store) FindEmeaMarinePaymentBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaMarinePayment, error) {
	const q = `SELECT payment_no, marine_ref, port_of_discharge, reserve_amount, gross_amount, sum_insured
		FROM qnm.emea_marine_payment WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePaymentBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePayment
	for rows.Next() {
		var r EmeaMarinePayment
		if err := rows.Scan(&r.PaymentNo, &r.MarineRef, &r.PortOfDischarge, &r.ReserveAmount, &r.GrossAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarinePaymentWithinAppetite loads emea marine payment before it reaches the ledger.
func IsEmeaMarinePaymentWithinAppetite(amount float64, ceiling float64) bool {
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

