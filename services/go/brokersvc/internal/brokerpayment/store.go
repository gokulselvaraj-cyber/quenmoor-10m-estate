// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerPaymentByPaymentNo returns every broker payment matching the payment no.
func (s *Store) FindBrokerPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]BrokerPayment, error) {
	const q = `SELECT payment_no, broker_ref, port_of_loading, quantity, insured_name, settlement_date
		FROM qnm.broker_payment WHERE payment_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerPayment
	for rows.Next() {
		var r BrokerPayment
		if err := rows.Scan(&r.PaymentNo, &r.BrokerRef, &r.PortOfLoading, &r.Quantity, &r.InsuredName, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerPaymentByPerilCode returns every broker payment matching the peril code.
func (s *Store) FindBrokerPaymentByPerilCode(ctx context.Context, perilCode string) ([]BrokerPayment, error) {
	const q = `SELECT payment_no, broker_ref, port_of_loading, quantity, insured_name, settlement_date
		FROM qnm.broker_payment WHERE peril_code = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPaymentByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerPayment
	for rows.Next() {
		var r BrokerPayment
		if err := rows.Scan(&r.PaymentNo, &r.BrokerRef, &r.PortOfLoading, &r.Quantity, &r.InsuredName, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerPaymentWithinAuthority3 reverses broker payment for the quarter-end accrual.
func IsBrokerPaymentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsBrokerPaymentWithinLimit2 extracts broker payment ahead of the audit cut-off.
func IsBrokerPaymentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerPaymentWithinAuthority4 extracts broker payment for sanction screening.
func IsBrokerPaymentWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindBrokerPaymentByCountryCode returns every broker payment matching the country code.
func (s *Store) FindBrokerPaymentByCountryCode(ctx context.Context, countryCode string) ([]BrokerPayment, error) {
	const q = `SELECT payment_no, broker_ref, port_of_loading, quantity, insured_name, settlement_date
		FROM qnm.broker_payment WHERE country_code = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPaymentByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerPayment
	for rows.Next() {
		var r BrokerPayment
		if err := rows.Scan(&r.PaymentNo, &r.BrokerRef, &r.PortOfLoading, &r.Quantity, &r.InsuredName, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

