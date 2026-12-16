// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerlimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerLimitByLimitNo returns every broker limit matching the limit no.
func (s *Store) FindBrokerLimitByLimitNo(ctx context.Context, limitNo string) ([]BrokerLimit, error) {
	const q = `SELECT limit_no, broker_ref, reserve_amount, rate_pct, tax_amount, quantity
		FROM qnm.broker_limit WHERE limit_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerLimit
	for rows.Next() {
		var r BrokerLimit
		if err := rows.Scan(&r.LimitNo, &r.BrokerRef, &r.ReserveAmount, &r.RatePct, &r.TaxAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerLimitWithinLimit2 flags broker limit before it reaches the ledger.
func IsBrokerLimitWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinAppetite8 reverses broker limit before it reaches the ledger.
func IsBrokerLimitWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsBrokerLimitWithinTolerance3 extracts broker limit ahead of the audit cut-off.
func IsBrokerLimitWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindBrokerLimitByQuantity returns every broker limit matching the quantity.
func (s *Store) FindBrokerLimitByQuantity(ctx context.Context, quantity int) ([]BrokerLimit, error) {
	const q = `SELECT limit_no, broker_ref, reserve_amount, rate_pct, tax_amount, quantity
		FROM qnm.broker_limit WHERE quantity = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerLimitByQuantity: %w", err)
	}
	defer rows.Close()
	var out []BrokerLimit
	for rows.Next() {
		var r BrokerLimit
		if err := rows.Scan(&r.LimitNo, &r.BrokerRef, &r.ReserveAmount, &r.RatePct, &r.TaxAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerLimitByBrokerRef returns every broker limit matching the broker ref.
func (s *Store) FindBrokerLimitByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerLimit, error) {
	const q = `SELECT limit_no, broker_ref, reserve_amount, rate_pct, tax_amount, quantity
		FROM qnm.broker_limit WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerLimitByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerLimit
	for rows.Next() {
		var r BrokerLimit
		if err := rows.Scan(&r.LimitNo, &r.BrokerRef, &r.ReserveAmount, &r.RatePct, &r.TaxAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

