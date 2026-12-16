// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitypayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityPaymentByPaymentNo returns every emea liability payment matching the payment no.
func (s *Store) FindEmeaLiabilityPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaLiabilityPayment, error) {
	const q = `SELECT payment_no, liability_ref, broker_ref, voyage_ref, cancelled_flag, tax_amount
		FROM qnm.emea_liability_payment WHERE payment_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPayment
	for rows.Next() {
		var r EmeaLiabilityPayment
		if err := rows.Scan(&r.PaymentNo, &r.LiabilityRef, &r.BrokerRef, &r.VoyageRef, &r.CancelledFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityPaymentWithinTolerance extracts emea liability payment for the claims handler queue.
func IsEmeaLiabilityPaymentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPaymentWithinAuthority reconciles emea liability payment once the treaty year rolls over.
func IsEmeaLiabilityPaymentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPaymentWithinAppetite5 reverses emea liability payment ahead of the audit cut-off.
func IsEmeaLiabilityPaymentWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPaymentWithinAuthority2 archives emea liability payment for sanction screening.
func IsEmeaLiabilityPaymentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPaymentWithinAuthority3 posts emea liability payment for the monthly bordereau.
func IsEmeaLiabilityPaymentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityPaymentWithinTolerance2 archives emea liability payment ahead of the audit cut-off.
func IsEmeaLiabilityPaymentWithinTolerance2(amount float64, ceiling float64) bool {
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

