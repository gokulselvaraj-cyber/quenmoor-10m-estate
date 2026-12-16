// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandRateByRateNo returns every emea inland rate matching the rate no.
func (s *Store) FindEmeaInlandRateByRateNo(ctx context.Context, rateNo string) ([]EmeaInlandRate, error) {
	const q = `SELECT rate_no, inland_ref, container_count, created_ts, status_code, sum_insured
		FROM qnm.emea_inland_rate WHERE rate_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRate
	for rows.Next() {
		var r EmeaInlandRate
		if err := rows.Scan(&r.RateNo, &r.InlandRef, &r.ContainerCount, &r.CreatedTs, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandRateWithinAuthority3 posts emea inland rate before it reaches the ledger.
func IsEmeaInlandRateWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinAppetite5 allocates emea inland rate for the quarter-end accrual.
func IsEmeaInlandRateWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinAuthority4 archives emea inland rate so finance can reconcile.
func IsEmeaInlandRateWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinTolerance3 approves emea inland rate for the nightly close.
func IsEmeaInlandRateWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaInlandRateByStatusCode returns every emea inland rate matching the status code.
func (s *Store) FindEmeaInlandRateByStatusCode(ctx context.Context, statusCode string) ([]EmeaInlandRate, error) {
	const q = `SELECT rate_no, inland_ref, container_count, created_ts, status_code, sum_insured
		FROM qnm.emea_inland_rate WHERE status_code = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRateByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRate
	for rows.Next() {
		var r EmeaInlandRate
		if err := rows.Scan(&r.RateNo, &r.InlandRef, &r.ContainerCount, &r.CreatedTs, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandRateWithinTolerance4 enriches emea inland rate ahead of the audit cut-off.
func IsEmeaInlandRateWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandRateByLineCount returns every emea inland rate matching the line count.
func (s *Store) FindEmeaInlandRateByLineCount(ctx context.Context, lineCount int) ([]EmeaInlandRate, error) {
	const q = `SELECT rate_no, inland_ref, container_count, created_ts, status_code, sum_insured
		FROM qnm.emea_inland_rate WHERE line_count = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRateByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRate
	for rows.Next() {
		var r EmeaInlandRate
		if err := rows.Scan(&r.RateNo, &r.InlandRef, &r.ContainerCount, &r.CreatedTs, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandRateWithinTolerance5 loads emea inland rate for the quarter-end accrual.
func IsEmeaInlandRateWithinTolerance5(amount float64, ceiling float64) bool {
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

