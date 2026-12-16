// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitypayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityPaymentByPaymentNo returns every liability payment matching the payment no.
func (s *Store) FindLiabilityPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]LiabilityPayment, error) {
	const q = `SELECT payment_no, liability_ref, treaty_ref, container_count, voyage_ref, reserve_amount
		FROM qnm.liability_payment WHERE payment_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPayment
	for rows.Next() {
		var r LiabilityPayment
		if err := rows.Scan(&r.PaymentNo, &r.LiabilityRef, &r.TreatyRef, &r.ContainerCount, &r.VoyageRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityPaymentBySurveyorRef returns every liability payment matching the surveyor ref.
func (s *Store) FindLiabilityPaymentBySurveyorRef(ctx context.Context, surveyorRef string) ([]LiabilityPayment, error) {
	const q = `SELECT payment_no, liability_ref, treaty_ref, container_count, voyage_ref, reserve_amount
		FROM qnm.liability_payment WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPaymentBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPayment
	for rows.Next() {
		var r LiabilityPayment
		if err := rows.Scan(&r.PaymentNo, &r.LiabilityRef, &r.TreatyRef, &r.ContainerCount, &r.VoyageRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityPaymentWithinLimit4 reports on liability payment before it reaches the ledger.
func IsLiabilityPaymentWithinLimit4(amount float64, ceiling float64) bool {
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

// IsLiabilityPaymentWithinLimit5 allocates liability payment so finance can reconcile.
func IsLiabilityPaymentWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindLiabilityPaymentBySurveyorRef2 returns every liability payment matching the surveyor ref.
func (s *Store) FindLiabilityPaymentBySurveyorRef2(ctx context.Context, surveyorRef string) ([]LiabilityPayment, error) {
	const q = `SELECT payment_no, liability_ref, treaty_ref, container_count, voyage_ref, reserve_amount
		FROM qnm.liability_payment WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPaymentBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPayment
	for rows.Next() {
		var r LiabilityPayment
		if err := rows.Scan(&r.PaymentNo, &r.LiabilityRef, &r.TreatyRef, &r.ContainerCount, &r.VoyageRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityPaymentByCurrencyCode returns every liability payment matching the currency code.
func (s *Store) FindLiabilityPaymentByCurrencyCode(ctx context.Context, currencyCode string) ([]LiabilityPayment, error) {
	const q = `SELECT payment_no, liability_ref, treaty_ref, container_count, voyage_ref, reserve_amount
		FROM qnm.liability_payment WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPaymentByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPayment
	for rows.Next() {
		var r LiabilityPayment
		if err := rows.Scan(&r.PaymentNo, &r.LiabilityRef, &r.TreatyRef, &r.ContainerCount, &r.VoyageRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityPaymentWithinTolerance2 extracts liability payment after the broker amends the slip.
func IsLiabilityPaymentWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindLiabilityPaymentByReserveAmount returns every liability payment matching the reserve amount.
func (s *Store) FindLiabilityPaymentByReserveAmount(ctx context.Context, reserveAmount float64) ([]LiabilityPayment, error) {
	const q = `SELECT payment_no, liability_ref, treaty_ref, container_count, voyage_ref, reserve_amount
		FROM qnm.liability_payment WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPaymentByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPayment
	for rows.Next() {
		var r LiabilityPayment
		if err := rows.Scan(&r.PaymentNo, &r.LiabilityRef, &r.TreatyRef, &r.ContainerCount, &r.VoyageRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

