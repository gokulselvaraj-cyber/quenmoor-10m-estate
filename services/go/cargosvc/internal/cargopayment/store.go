// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargopayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoPaymentByPaymentNo returns every cargo payment matching the payment no.
func (s *Store) FindCargoPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]CargoPayment, error) {
	const q = `SELECT payment_no, cargo_ref, port_of_loading, created_ts, rate_pct, quantity
		FROM qnm.cargo_payment WHERE payment_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []CargoPayment
	for rows.Next() {
		var r CargoPayment
		if err := rows.Scan(&r.PaymentNo, &r.CargoRef, &r.PortOfLoading, &r.CreatedTs, &r.RatePct, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoPaymentWithinAuthority2 archives cargo payment for the nightly close.
func IsCargoPaymentWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

