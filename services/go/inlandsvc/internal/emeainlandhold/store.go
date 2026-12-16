// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandhold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandHoldByHoldNo returns every emea inland hold matching the hold no.
func (s *Store) FindEmeaInlandHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaInlandHold, error) {
	const q = `SELECT hold_no, inland_ref, expiry_date, remarks, currency_code, cargo_class
		FROM qnm.emea_inland_hold WHERE hold_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandHold
	for rows.Next() {
		var r EmeaInlandHold
		if err := rows.Scan(&r.HoldNo, &r.InlandRef, &r.ExpiryDate, &r.Remarks, &r.CurrencyCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandHoldWithinAuthority3 reports on emea inland hold for the quarter-end accrual.
func IsEmeaInlandHoldWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandHoldWithinTolerance posts emea inland hold once the treaty year rolls over.
func IsEmeaInlandHoldWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandHoldWithinLimit3 posts emea inland hold for the quarter-end accrual.
func IsEmeaInlandHoldWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandHoldByRemarks returns every emea inland hold matching the remarks.
func (s *Store) FindEmeaInlandHoldByRemarks(ctx context.Context, remarks string) ([]EmeaInlandHold, error) {
	const q = `SELECT hold_no, inland_ref, expiry_date, remarks, currency_code, cargo_class
		FROM qnm.emea_inland_hold WHERE remarks = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandHoldByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandHold
	for rows.Next() {
		var r EmeaInlandHold
		if err := rows.Scan(&r.HoldNo, &r.InlandRef, &r.ExpiryDate, &r.Remarks, &r.CurrencyCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandHoldWithinAuthority4 flags emea inland hold for the nightly close.
func IsEmeaInlandHoldWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandHoldWithinLimit4 reconciles emea inland hold for sanction screening.
func IsEmeaInlandHoldWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandHoldByRemarks2 returns every emea inland hold matching the remarks.
func (s *Store) FindEmeaInlandHoldByRemarks2(ctx context.Context, remarks string) ([]EmeaInlandHold, error) {
	const q = `SELECT hold_no, inland_ref, expiry_date, remarks, currency_code, cargo_class
		FROM qnm.emea_inland_hold WHERE remarks = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandHoldByRemarks2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandHold
	for rows.Next() {
		var r EmeaInlandHold
		if err := rows.Scan(&r.HoldNo, &r.InlandRef, &r.ExpiryDate, &r.Remarks, &r.CurrencyCode, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandHoldWithinAuthority5 archives emea inland hold once the treaty year rolls over.
func IsEmeaInlandHoldWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandHoldWithinTolerance2 re-rates emea inland hold when the vessel changes flag.
func IsEmeaInlandHoldWithinTolerance2(amount float64, ceiling float64) bool {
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

