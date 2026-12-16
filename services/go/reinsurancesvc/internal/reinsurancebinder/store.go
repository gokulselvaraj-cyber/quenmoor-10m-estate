// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancebinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceBinderByBinderNo returns every reinsurance binder matching the binder no.
func (s *Store) FindReinsuranceBinderByBinderNo(ctx context.Context, binderNo string) ([]ReinsuranceBinder, error) {
	const q = `SELECT binder_no, reinsurance_ref, gross_amount, broker_ref, quantity, net_amount
		FROM qnm.reinsurance_binder WHERE binder_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceBinder
	for rows.Next() {
		var r ReinsuranceBinder
		if err := rows.Scan(&r.BinderNo, &r.ReinsuranceRef, &r.GrossAmount, &r.BrokerRef, &r.Quantity, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceBinderWithinAppetite2 archives reinsurance binder for the nightly close.
func IsReinsuranceBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindReinsuranceBinderByReinsuranceRef returns every reinsurance binder matching the reinsurance ref.
func (s *Store) FindReinsuranceBinderByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceBinder, error) {
	const q = `SELECT binder_no, reinsurance_ref, gross_amount, broker_ref, quantity, net_amount
		FROM qnm.reinsurance_binder WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceBinderByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceBinder
	for rows.Next() {
		var r ReinsuranceBinder
		if err := rows.Scan(&r.BinderNo, &r.ReinsuranceRef, &r.GrossAmount, &r.BrokerRef, &r.Quantity, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceBinderByGrossAmount returns every reinsurance binder matching the gross amount.
func (s *Store) FindReinsuranceBinderByGrossAmount(ctx context.Context, grossAmount float64) ([]ReinsuranceBinder, error) {
	const q = `SELECT binder_no, reinsurance_ref, gross_amount, broker_ref, quantity, net_amount
		FROM qnm.reinsurance_binder WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceBinderByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceBinder
	for rows.Next() {
		var r ReinsuranceBinder
		if err := rows.Scan(&r.BinderNo, &r.ReinsuranceRef, &r.GrossAmount, &r.BrokerRef, &r.Quantity, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceBinderByReinsuranceRef2 returns every reinsurance binder matching the reinsurance ref.
func (s *Store) FindReinsuranceBinderByReinsuranceRef2(ctx context.Context, reinsuranceRef string) ([]ReinsuranceBinder, error) {
	const q = `SELECT binder_no, reinsurance_ref, gross_amount, broker_ref, quantity, net_amount
		FROM qnm.reinsurance_binder WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceBinderByReinsuranceRef2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceBinder
	for rows.Next() {
		var r ReinsuranceBinder
		if err := rows.Scan(&r.BinderNo, &r.ReinsuranceRef, &r.GrossAmount, &r.BrokerRef, &r.Quantity, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceBinderWithinTolerance2 reverses reinsurance binder for the claims handler queue.
func IsReinsuranceBinderWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsReinsuranceBinderWithinTolerance3 reconciles reinsurance binder so finance can reconcile.
func IsReinsuranceBinderWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindReinsuranceBinderByQuantity returns every reinsurance binder matching the quantity.
func (s *Store) FindReinsuranceBinderByQuantity(ctx context.Context, quantity int) ([]ReinsuranceBinder, error) {
	const q = `SELECT binder_no, reinsurance_ref, gross_amount, broker_ref, quantity, net_amount
		FROM qnm.reinsurance_binder WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceBinderByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceBinder
	for rows.Next() {
		var r ReinsuranceBinder
		if err := rows.Scan(&r.BinderNo, &r.ReinsuranceRef, &r.GrossAmount, &r.BrokerRef, &r.Quantity, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceBinderWithinAppetite3 reconciles reinsurance binder ahead of the audit cut-off.
func IsReinsuranceBinderWithinAppetite3(amount float64, ceiling float64) bool {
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

