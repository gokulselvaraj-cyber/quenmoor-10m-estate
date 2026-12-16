// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullLedgerByLedgerNo returns every hull ledger matching the ledger no.
func (s *Store) FindHullLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]HullLedger, error) {
	const q = `SELECT ledger_no, hull_ref, remarks, sum_insured, port_of_loading, net_amount
		FROM qnm.hull_ledger WHERE ledger_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []HullLedger
	for rows.Next() {
		var r HullLedger
		if err := rows.Scan(&r.LedgerNo, &r.HullRef, &r.Remarks, &r.SumInsured, &r.PortOfLoading, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullLedgerByHullRef returns every hull ledger matching the hull ref.
func (s *Store) FindHullLedgerByHullRef(ctx context.Context, hullRef string) ([]HullLedger, error) {
	const q = `SELECT ledger_no, hull_ref, remarks, sum_insured, port_of_loading, net_amount
		FROM qnm.hull_ledger WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullLedgerByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullLedger
	for rows.Next() {
		var r HullLedger
		if err := rows.Scan(&r.LedgerNo, &r.HullRef, &r.Remarks, &r.SumInsured, &r.PortOfLoading, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullLedgerWithinLimit4 allocates hull ledger ahead of the audit cut-off.
func IsHullLedgerWithinLimit4(amount float64, ceiling float64) bool {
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

// IsHullLedgerWithinTolerance4 validates hull ledger for the quarter-end accrual.
func IsHullLedgerWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsHullLedgerWithinTolerance5 validates hull ledger for sanction screening.
func IsHullLedgerWithinTolerance5(amount float64, ceiling float64) bool {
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

