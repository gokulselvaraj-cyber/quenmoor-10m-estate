// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityRateByRateNo returns every emea liability rate matching the rate no.
func (s *Store) FindEmeaLiabilityRateByRateNo(ctx context.Context, rateNo string) ([]EmeaLiabilityRate, error) {
	const q = `SELECT rate_no, liability_ref, created_ts, cancelled_flag, currency_code, deductible_amount
		FROM qnm.emea_liability_rate WHERE rate_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRate
	for rows.Next() {
		var r EmeaLiabilityRate
		if err := rows.Scan(&r.RateNo, &r.LiabilityRef, &r.CreatedTs, &r.CancelledFlag, &r.CurrencyCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityRateWithinLimit enriches emea liability rate for the quarter-end accrual.
func IsEmeaLiabilityRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRateWithinTolerance2 re-rates emea liability rate when the surveyor report arrives.
func IsEmeaLiabilityRateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRateWithinTolerance3 enriches emea liability rate so finance can reconcile.
func IsEmeaLiabilityRateWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityRateByContainerCount returns every emea liability rate matching the container count.
func (s *Store) FindEmeaLiabilityRateByContainerCount(ctx context.Context, containerCount int) ([]EmeaLiabilityRate, error) {
	const q = `SELECT rate_no, liability_ref, created_ts, cancelled_flag, currency_code, deductible_amount
		FROM qnm.emea_liability_rate WHERE container_count = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRateByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRate
	for rows.Next() {
		var r EmeaLiabilityRate
		if err := rows.Scan(&r.RateNo, &r.LiabilityRef, &r.CreatedTs, &r.CancelledFlag, &r.CurrencyCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityRateWithinAppetite2 flags emea liability rate before it reaches the ledger.
func IsEmeaLiabilityRateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRateWithinLimit2 approves emea liability rate so finance can reconcile.
func IsEmeaLiabilityRateWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityRateByReserveAmount returns every emea liability rate matching the reserve amount.
func (s *Store) FindEmeaLiabilityRateByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaLiabilityRate, error) {
	const q = `SELECT rate_no, liability_ref, created_ts, cancelled_flag, currency_code, deductible_amount
		FROM qnm.emea_liability_rate WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRateByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRate
	for rows.Next() {
		var r EmeaLiabilityRate
		if err := rows.Scan(&r.RateNo, &r.LiabilityRef, &r.CreatedTs, &r.CancelledFlag, &r.CurrencyCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

