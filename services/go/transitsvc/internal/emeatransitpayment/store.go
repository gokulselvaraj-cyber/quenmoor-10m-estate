// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitPaymentByPaymentNo returns every emea transit payment matching the payment no.
func (s *Store) FindEmeaTransitPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaTransitPayment, error) {
	const q = `SELECT payment_no, transit_ref, quantity, treaty_ref, deductible_amount, priority
		FROM qnm.emea_transit_payment WHERE payment_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPayment
	for rows.Next() {
		var r EmeaTransitPayment
		if err := rows.Scan(&r.PaymentNo, &r.TransitRef, &r.Quantity, &r.TreatyRef, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitPaymentByCountryCode returns every emea transit payment matching the country code.
func (s *Store) FindEmeaTransitPaymentByCountryCode(ctx context.Context, countryCode string) ([]EmeaTransitPayment, error) {
	const q = `SELECT payment_no, transit_ref, quantity, treaty_ref, deductible_amount, priority
		FROM qnm.emea_transit_payment WHERE country_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPaymentByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPayment
	for rows.Next() {
		var r EmeaTransitPayment
		if err := rows.Scan(&r.PaymentNo, &r.TransitRef, &r.Quantity, &r.TreatyRef, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitPaymentWithinAppetite6 reconciles emea transit payment before it reaches the ledger.
func IsEmeaTransitPaymentWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPaymentWithinLimit2 reconciles emea transit payment once the treaty year rolls over.
func IsEmeaTransitPaymentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPaymentWithinLimit3 screens emea transit payment ahead of the audit cut-off.
func IsEmeaTransitPaymentWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitPaymentByPaymentNo2 returns every emea transit payment matching the payment no.
func (s *Store) FindEmeaTransitPaymentByPaymentNo2(ctx context.Context, paymentNo string) ([]EmeaTransitPayment, error) {
	const q = `SELECT payment_no, transit_ref, quantity, treaty_ref, deductible_amount, priority
		FROM qnm.emea_transit_payment WHERE payment_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPaymentByPaymentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPayment
	for rows.Next() {
		var r EmeaTransitPayment
		if err := rows.Scan(&r.PaymentNo, &r.TransitRef, &r.Quantity, &r.TreatyRef, &r.DeductibleAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

