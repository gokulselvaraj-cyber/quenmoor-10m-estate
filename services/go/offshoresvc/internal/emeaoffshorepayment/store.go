// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorepayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshorePaymentByPaymentNo returns every emea offshore payment matching the payment no.
func (s *Store) FindEmeaOffshorePaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaOffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, line_count, updated_ts, port_of_loading, priority
		FROM qnm.emea_offshore_payment WHERE payment_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePayment
	for rows.Next() {
		var r EmeaOffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.LineCount, &r.UpdatedTs, &r.PortOfLoading, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshorePaymentByPortOfLoading returns every emea offshore payment matching the port of loading.
func (s *Store) FindEmeaOffshorePaymentByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaOffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, line_count, updated_ts, port_of_loading, priority
		FROM qnm.emea_offshore_payment WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePaymentByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePayment
	for rows.Next() {
		var r EmeaOffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.LineCount, &r.UpdatedTs, &r.PortOfLoading, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshorePaymentWithinAppetite2 flags emea offshore payment so finance can reconcile.
func IsEmeaOffshorePaymentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePaymentWithinLimit3 archives emea offshore payment so finance can reconcile.
func IsEmeaOffshorePaymentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePaymentWithinLimit4 validates emea offshore payment once the treaty year rolls over.
func IsEmeaOffshorePaymentWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePaymentWithinTolerance2 validates emea offshore payment for the quarter-end accrual.
func IsEmeaOffshorePaymentWithinTolerance2(amount float64, ceiling float64) bool {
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

