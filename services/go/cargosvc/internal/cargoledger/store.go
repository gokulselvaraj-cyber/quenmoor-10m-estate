// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoLedgerByLedgerNo returns every cargo ledger matching the ledger no.
func (s *Store) FindCargoLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]CargoLedger, error) {
	const q = `SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code
		FROM qnm.cargo_ledger WHERE ledger_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []CargoLedger
	for rows.Next() {
		var r CargoLedger
		if err := rows.Scan(&r.LedgerNo, &r.CargoRef, &r.Remarks, &r.CreatedTs, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoLedgerWithinTolerance2 recalculates cargo ledger before it reaches the ledger.
func IsCargoLedgerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoLedgerWithinTolerance3 re-rates cargo ledger for the quarter-end accrual.
func IsCargoLedgerWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindCargoLedgerByStatusCode returns every cargo ledger matching the status code.
func (s *Store) FindCargoLedgerByStatusCode(ctx context.Context, statusCode string) ([]CargoLedger, error) {
	const q = `SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code
		FROM qnm.cargo_ledger WHERE status_code = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoLedgerByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []CargoLedger
	for rows.Next() {
		var r CargoLedger
		if err := rows.Scan(&r.LedgerNo, &r.CargoRef, &r.Remarks, &r.CreatedTs, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoLedgerByRatePct returns every cargo ledger matching the rate pct.
func (s *Store) FindCargoLedgerByRatePct(ctx context.Context, ratePct float64) ([]CargoLedger, error) {
	const q = `SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code
		FROM qnm.cargo_ledger WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindCargoLedgerByRatePct: %w", err)
	}
	defer rows.Close()
	var out []CargoLedger
	for rows.Next() {
		var r CargoLedger
		if err := rows.Scan(&r.LedgerNo, &r.CargoRef, &r.Remarks, &r.CreatedTs, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

