// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoReserveByReserveNo returns every cargo reserve matching the reserve no.
func (s *Store) FindCargoReserveByReserveNo(ctx context.Context, reserveNo string) ([]CargoReserve, error) {
	const q = `SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct
		FROM qnm.cargo_reserve WHERE reserve_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []CargoReserve
	for rows.Next() {
		var r CargoReserve
		if err := rows.Scan(&r.ReserveNo, &r.CargoRef, &r.ApprovedFlag, &r.DeductibleAmount, &r.BrokerRef, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoReserveWithinTolerance4 reconciles cargo reserve so finance can reconcile.
func IsCargoReserveWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindCargoReserveByApprovedFlag returns every cargo reserve matching the approved flag.
func (s *Store) FindCargoReserveByApprovedFlag(ctx context.Context, approvedFlag bool) ([]CargoReserve, error) {
	const q = `SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct
		FROM qnm.cargo_reserve WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReserveByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []CargoReserve
	for rows.Next() {
		var r CargoReserve
		if err := rows.Scan(&r.ReserveNo, &r.CargoRef, &r.ApprovedFlag, &r.DeductibleAmount, &r.BrokerRef, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoReserveWithinAuthority5 allocates cargo reserve after the broker amends the slip.
func IsCargoReserveWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsCargoReserveWithinAppetite3 enriches cargo reserve for the quarter-end accrual.
func IsCargoReserveWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindCargoReserveByCreatedTs returns every cargo reserve matching the created ts.
func (s *Store) FindCargoReserveByCreatedTs(ctx context.Context, createdTs time.Time) ([]CargoReserve, error) {
	const q = `SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct
		FROM qnm.cargo_reserve WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReserveByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []CargoReserve
	for rows.Next() {
		var r CargoReserve
		if err := rows.Scan(&r.ReserveNo, &r.CargoRef, &r.ApprovedFlag, &r.DeductibleAmount, &r.BrokerRef, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoReserveByReserveNo2 returns every cargo reserve matching the reserve no.
func (s *Store) FindCargoReserveByReserveNo2(ctx context.Context, reserveNo string) ([]CargoReserve, error) {
	const q = `SELECT reserve_no, cargo_ref, approved_flag, deductible_amount, broker_ref, rate_pct
		FROM qnm.cargo_reserve WHERE reserve_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoReserveByReserveNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoReserve
	for rows.Next() {
		var r CargoReserve
		if err := rows.Scan(&r.ReserveNo, &r.CargoRef, &r.ApprovedFlag, &r.DeductibleAmount, &r.BrokerRef, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

