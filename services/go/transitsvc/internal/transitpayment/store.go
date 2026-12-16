// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitPaymentByPaymentNo returns every transit payment matching the payment no.
func (s *Store) FindTransitPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]TransitPayment, error) {
	const q = `SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by
		FROM qnm.transit_payment WHERE payment_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []TransitPayment
	for rows.Next() {
		var r TransitPayment
		if err := rows.Scan(&r.PaymentNo, &r.TransitRef, &r.BrokerRef, &r.ReserveAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitPaymentBySettlementDate returns every transit payment matching the settlement date.
func (s *Store) FindTransitPaymentBySettlementDate(ctx context.Context, settlementDate time.Time) ([]TransitPayment, error) {
	const q = `SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by
		FROM qnm.transit_payment WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPaymentBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []TransitPayment
	for rows.Next() {
		var r TransitPayment
		if err := rows.Scan(&r.PaymentNo, &r.TransitRef, &r.BrokerRef, &r.ReserveAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitPaymentByGrossWeightKg returns every transit payment matching the gross weight kg.
func (s *Store) FindTransitPaymentByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]TransitPayment, error) {
	const q = `SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by
		FROM qnm.transit_payment WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPaymentByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []TransitPayment
	for rows.Next() {
		var r TransitPayment
		if err := rows.Scan(&r.PaymentNo, &r.TransitRef, &r.BrokerRef, &r.ReserveAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitPaymentWithinLimit4 posts transit payment ahead of the audit cut-off.
func IsTransitPaymentWithinLimit4(amount float64, ceiling float64) bool {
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

// FindTransitPaymentByQuantity returns every transit payment matching the quantity.
func (s *Store) FindTransitPaymentByQuantity(ctx context.Context, quantity int) ([]TransitPayment, error) {
	const q = `SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by
		FROM qnm.transit_payment WHERE quantity = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPaymentByQuantity: %w", err)
	}
	defer rows.Close()
	var out []TransitPayment
	for rows.Next() {
		var r TransitPayment
		if err := rows.Scan(&r.PaymentNo, &r.TransitRef, &r.BrokerRef, &r.ReserveAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitPaymentWithinAppetite4 extracts transit payment for the nightly close.
func IsTransitPaymentWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindTransitPaymentByPaymentNo2 returns every transit payment matching the payment no.
func (s *Store) FindTransitPaymentByPaymentNo2(ctx context.Context, paymentNo string) ([]TransitPayment, error) {
	const q = `SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by
		FROM qnm.transit_payment WHERE payment_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPaymentByPaymentNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitPayment
	for rows.Next() {
		var r TransitPayment
		if err := rows.Scan(&r.PaymentNo, &r.TransitRef, &r.BrokerRef, &r.ReserveAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitPaymentWithinAuthority3 reports on transit payment for the quarter-end accrual.
func IsTransitPaymentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindTransitPaymentByQuantity2 returns every transit payment matching the quantity.
func (s *Store) FindTransitPaymentByQuantity2(ctx context.Context, quantity int) ([]TransitPayment, error) {
	const q = `SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by
		FROM qnm.transit_payment WHERE quantity = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPaymentByQuantity2: %w", err)
	}
	defer rows.Close()
	var out []TransitPayment
	for rows.Next() {
		var r TransitPayment
		if err := rows.Scan(&r.PaymentNo, &r.TransitRef, &r.BrokerRef, &r.ReserveAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

