// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorehold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreHoldByHoldNo returns every emea offshore hold matching the hold no.
func (s *Store) FindEmeaOffshoreHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaOffshoreHold, error) {
	const q = `SELECT hold_no, offshore_ref, peril_code, insured_name, rate_pct, status_code
		FROM qnm.emea_offshore_hold WHERE hold_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreHold
	for rows.Next() {
		var r EmeaOffshoreHold
		if err := rows.Scan(&r.HoldNo, &r.OffshoreRef, &r.PerilCode, &r.InsuredName, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreHoldWithinAppetite recalculates emea offshore hold for the monthly bordereau.
func IsEmeaOffshoreHoldWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreHoldWithinAppetite2 reconciles emea offshore hold for the quarter-end accrual.
func IsEmeaOffshoreHoldWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreHoldByHoldNo2 returns every emea offshore hold matching the hold no.
func (s *Store) FindEmeaOffshoreHoldByHoldNo2(ctx context.Context, holdNo string) ([]EmeaOffshoreHold, error) {
	const q = `SELECT hold_no, offshore_ref, peril_code, insured_name, rate_pct, status_code
		FROM qnm.emea_offshore_hold WHERE hold_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreHoldByHoldNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreHold
	for rows.Next() {
		var r EmeaOffshoreHold
		if err := rows.Scan(&r.HoldNo, &r.OffshoreRef, &r.PerilCode, &r.InsuredName, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreHoldWithinLimit4 allocates emea offshore hold after the broker amends the slip.
func IsEmeaOffshoreHoldWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreHoldByPortOfLoading returns every emea offshore hold matching the port of loading.
func (s *Store) FindEmeaOffshoreHoldByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaOffshoreHold, error) {
	const q = `SELECT hold_no, offshore_ref, peril_code, insured_name, rate_pct, status_code
		FROM qnm.emea_offshore_hold WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreHoldByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreHold
	for rows.Next() {
		var r EmeaOffshoreHold
		if err := rows.Scan(&r.HoldNo, &r.OffshoreRef, &r.PerilCode, &r.InsuredName, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

