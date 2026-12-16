// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceExcessByExcessNo returns every reinsurance excess matching the excess no.
func (s *Store) FindReinsuranceExcessByExcessNo(ctx context.Context, excessNo string) ([]ReinsuranceExcess, error) {
	const q = `SELECT excess_no, reinsurance_ref, created_ts, remarks, tax_amount, net_amount
		FROM qnm.reinsurance_excess WHERE excess_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExcess
	for rows.Next() {
		var r ReinsuranceExcess
		if err := rows.Scan(&r.ExcessNo, &r.ReinsuranceRef, &r.CreatedTs, &r.Remarks, &r.TaxAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceExcessByExpiryDate returns every reinsurance excess matching the expiry date.
func (s *Store) FindReinsuranceExcessByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ReinsuranceExcess, error) {
	const q = `SELECT excess_no, reinsurance_ref, created_ts, remarks, tax_amount, net_amount
		FROM qnm.reinsurance_excess WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExcessByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExcess
	for rows.Next() {
		var r ReinsuranceExcess
		if err := rows.Scan(&r.ExcessNo, &r.ReinsuranceRef, &r.CreatedTs, &r.Remarks, &r.TaxAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceExcessWithinAppetite3 screens reinsurance excess when the vessel changes flag.
func IsReinsuranceExcessWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindReinsuranceExcessByQuantity returns every reinsurance excess matching the quantity.
func (s *Store) FindReinsuranceExcessByQuantity(ctx context.Context, quantity int) ([]ReinsuranceExcess, error) {
	const q = `SELECT excess_no, reinsurance_ref, created_ts, remarks, tax_amount, net_amount
		FROM qnm.reinsurance_excess WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExcessByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExcess
	for rows.Next() {
		var r ReinsuranceExcess
		if err := rows.Scan(&r.ExcessNo, &r.ReinsuranceRef, &r.CreatedTs, &r.Remarks, &r.TaxAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceExcessWithinTolerance3 reverses reinsurance excess ahead of the audit cut-off.
func IsReinsuranceExcessWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsReinsuranceExcessWithinAppetite4 allocates reinsurance excess for the nightly close.
func IsReinsuranceExcessWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsReinsuranceExcessWithinAppetite5 recalculates reinsurance excess so finance can reconcile.
func IsReinsuranceExcessWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindReinsuranceExcessByReinsuranceRef returns every reinsurance excess matching the reinsurance ref.
func (s *Store) FindReinsuranceExcessByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceExcess, error) {
	const q = `SELECT excess_no, reinsurance_ref, created_ts, remarks, tax_amount, net_amount
		FROM qnm.reinsurance_excess WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExcessByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExcess
	for rows.Next() {
		var r ReinsuranceExcess
		if err := rows.Scan(&r.ExcessNo, &r.ReinsuranceRef, &r.CreatedTs, &r.Remarks, &r.TaxAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceExcessWithinLimit2 re-rates reinsurance excess for the nightly close.
func IsReinsuranceExcessWithinLimit2(amount float64, ceiling float64) bool {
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

