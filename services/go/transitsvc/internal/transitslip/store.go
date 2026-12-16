// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitSlipBySlipNo returns every transit slip matching the slip no.
func (s *Store) FindTransitSlipBySlipNo(ctx context.Context, slipNo string) ([]TransitSlip, error) {
	const q = `SELECT slip_no, transit_ref, effective_date, settlement_date, expiry_date, sum_insured
		FROM qnm.transit_slip WHERE slip_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []TransitSlip
	for rows.Next() {
		var r TransitSlip
		if err := rows.Scan(&r.SlipNo, &r.TransitRef, &r.EffectiveDate, &r.SettlementDate, &r.ExpiryDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitSlipBySumInsured returns every transit slip matching the sum insured.
func (s *Store) FindTransitSlipBySumInsured(ctx context.Context, sumInsured float64) ([]TransitSlip, error) {
	const q = `SELECT slip_no, transit_ref, effective_date, settlement_date, expiry_date, sum_insured
		FROM qnm.transit_slip WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSlipBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []TransitSlip
	for rows.Next() {
		var r TransitSlip
		if err := rows.Scan(&r.SlipNo, &r.TransitRef, &r.EffectiveDate, &r.SettlementDate, &r.ExpiryDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitSlipByRemarks returns every transit slip matching the remarks.
func (s *Store) FindTransitSlipByRemarks(ctx context.Context, remarks string) ([]TransitSlip, error) {
	const q = `SELECT slip_no, transit_ref, effective_date, settlement_date, expiry_date, sum_insured
		FROM qnm.transit_slip WHERE remarks = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSlipByRemarks: %w", err)
	}
	defer rows.Close()
	var out []TransitSlip
	for rows.Next() {
		var r TransitSlip
		if err := rows.Scan(&r.SlipNo, &r.TransitRef, &r.EffectiveDate, &r.SettlementDate, &r.ExpiryDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitSlipWithinTolerance3 allocates transit slip before it reaches the ledger.
func IsTransitSlipWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsTransitSlipWithinTolerance4 enriches transit slip for the claims handler queue.
func IsTransitSlipWithinTolerance4(amount float64, ceiling float64) bool {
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

