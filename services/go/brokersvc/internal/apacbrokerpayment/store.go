// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac broker payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerPaymentByPaymentNo returns every apac broker payment matching the payment no.
func (s *Store) FindApacBrokerPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]ApacBrokerPayment, error) {
	const q = `SELECT payment_no, broker_ref, peril_code, insured_name, effective_date, cargo_class
		FROM qnm.apac_broker_payment WHERE payment_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerPayment
	for rows.Next() {
		var r ApacBrokerPayment
		if err := rows.Scan(&r.PaymentNo, &r.BrokerRef, &r.PerilCode, &r.InsuredName, &r.EffectiveDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerPaymentByNetAmount returns every apac broker payment matching the net amount.
func (s *Store) FindApacBrokerPaymentByNetAmount(ctx context.Context, netAmount float64) ([]ApacBrokerPayment, error) {
	const q = `SELECT payment_no, broker_ref, peril_code, insured_name, effective_date, cargo_class
		FROM qnm.apac_broker_payment WHERE net_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerPaymentByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerPayment
	for rows.Next() {
		var r ApacBrokerPayment
		if err := rows.Scan(&r.PaymentNo, &r.BrokerRef, &r.PerilCode, &r.InsuredName, &r.EffectiveDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerPaymentWithinAppetite recalculates apac broker payment after the broker amends the slip.
func IsApacBrokerPaymentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacBrokerPaymentWithinAppetite2 extracts apac broker payment once the treaty year rolls over.
func IsApacBrokerPaymentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacBrokerPaymentWithinAuthority2 archives apac broker payment for the claims handler queue.
func IsApacBrokerPaymentWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindApacBrokerPaymentByEffectiveDate returns every apac broker payment matching the effective date.
func (s *Store) FindApacBrokerPaymentByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ApacBrokerPayment, error) {
	const q = `SELECT payment_no, broker_ref, peril_code, insured_name, effective_date, cargo_class
		FROM qnm.apac_broker_payment WHERE effective_date = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerPaymentByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerPayment
	for rows.Next() {
		var r ApacBrokerPayment
		if err := rows.Scan(&r.PaymentNo, &r.BrokerRef, &r.PerilCode, &r.InsuredName, &r.EffectiveDate, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

