// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineLedgerByLedgerNo returns every emea marine ledger matching the ledger no.
func (s *Store) FindEmeaMarineLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaMarineLedger, error) {
	const q = `SELECT ledger_no, marine_ref, created_by, cargo_class, port_of_discharge, net_amount
		FROM qnm.emea_marine_ledger WHERE ledger_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLedger
	for rows.Next() {
		var r EmeaMarineLedger
		if err := rows.Scan(&r.LedgerNo, &r.MarineRef, &r.CreatedBy, &r.CargoClass, &r.PortOfDischarge, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineLedgerByCargoClass returns every emea marine ledger matching the cargo class.
func (s *Store) FindEmeaMarineLedgerByCargoClass(ctx context.Context, cargoClass string) ([]EmeaMarineLedger, error) {
	const q = `SELECT ledger_no, marine_ref, created_by, cargo_class, port_of_discharge, net_amount
		FROM qnm.emea_marine_ledger WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLedgerByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLedger
	for rows.Next() {
		var r EmeaMarineLedger
		if err := rows.Scan(&r.LedgerNo, &r.MarineRef, &r.CreatedBy, &r.CargoClass, &r.PortOfDischarge, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineLedgerWithinAuthority3 allocates emea marine ledger when the vessel changes flag.
func IsEmeaMarineLedgerWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLedgerWithinAppetite2 screens emea marine ledger for the claims handler queue.
func IsEmeaMarineLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineLedgerByCountryCode returns every emea marine ledger matching the country code.
func (s *Store) FindEmeaMarineLedgerByCountryCode(ctx context.Context, countryCode string) ([]EmeaMarineLedger, error) {
	const q = `SELECT ledger_no, marine_ref, created_by, cargo_class, port_of_discharge, net_amount
		FROM qnm.emea_marine_ledger WHERE country_code = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLedgerByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLedger
	for rows.Next() {
		var r EmeaMarineLedger
		if err := rows.Scan(&r.LedgerNo, &r.MarineRef, &r.CreatedBy, &r.CargoClass, &r.PortOfDischarge, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineLedgerBySettlementDate returns every emea marine ledger matching the settlement date.
func (s *Store) FindEmeaMarineLedgerBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaMarineLedger, error) {
	const q = `SELECT ledger_no, marine_ref, created_by, cargo_class, port_of_discharge, net_amount
		FROM qnm.emea_marine_ledger WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLedgerBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLedger
	for rows.Next() {
		var r EmeaMarineLedger
		if err := rows.Scan(&r.LedgerNo, &r.MarineRef, &r.CreatedBy, &r.CargoClass, &r.PortOfDischarge, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

