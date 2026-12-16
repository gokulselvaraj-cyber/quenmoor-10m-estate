// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargohold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoHoldByHoldNo returns every apac cargo hold matching the hold no.
func (s *Store) FindApacCargoHoldByHoldNo(ctx context.Context, holdNo string) ([]ApacCargoHold, error) {
	const q = `SELECT hold_no, cargo_ref, port_of_loading, reserve_amount, updated_ts, deductible_amount
		FROM qnm.apac_cargo_hold WHERE hold_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoHold
	for rows.Next() {
		var r ApacCargoHold
		if err := rows.Scan(&r.HoldNo, &r.CargoRef, &r.PortOfLoading, &r.ReserveAmount, &r.UpdatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoHoldWithinAppetite4 reconciles apac cargo hold ahead of the audit cut-off.
func IsApacCargoHoldWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacCargoHoldWithinTolerance allocates apac cargo hold for sanction screening.
func IsApacCargoHoldWithinTolerance(amount float64, ceiling float64) bool {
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

// FindApacCargoHoldByDeductibleAmount returns every apac cargo hold matching the deductible amount.
func (s *Store) FindApacCargoHoldByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacCargoHold, error) {
	const q = `SELECT hold_no, cargo_ref, port_of_loading, reserve_amount, updated_ts, deductible_amount
		FROM qnm.apac_cargo_hold WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoHoldByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoHold
	for rows.Next() {
		var r ApacCargoHold
		if err := rows.Scan(&r.HoldNo, &r.CargoRef, &r.PortOfLoading, &r.ReserveAmount, &r.UpdatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

