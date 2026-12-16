// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandRateByRateNo returns every inland rate matching the rate no.
func (s *Store) FindInlandRateByRateNo(ctx context.Context, rateNo string) ([]InlandRate, error) {
	const q = `SELECT rate_no, inland_ref, contact_email, settlement_date, priority, rate_pct
		FROM qnm.inland_rate WHERE rate_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []InlandRate
	for rows.Next() {
		var r InlandRate
		if err := rows.Scan(&r.RateNo, &r.InlandRef, &r.ContactEmail, &r.SettlementDate, &r.Priority, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandRateByInsuredName returns every inland rate matching the insured name.
func (s *Store) FindInlandRateByInsuredName(ctx context.Context, insuredName string) ([]InlandRate, error) {
	const q = `SELECT rate_no, inland_ref, contact_email, settlement_date, priority, rate_pct
		FROM qnm.inland_rate WHERE insured_name = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRateByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []InlandRate
	for rows.Next() {
		var r InlandRate
		if err := rows.Scan(&r.RateNo, &r.InlandRef, &r.ContactEmail, &r.SettlementDate, &r.Priority, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandRateWithinAppetite recalculates inland rate so finance can reconcile.
func IsInlandRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandRateWithinTolerance2 loads inland rate before it reaches the ledger.
func IsInlandRateWithinTolerance2(amount float64, ceiling float64) bool {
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

