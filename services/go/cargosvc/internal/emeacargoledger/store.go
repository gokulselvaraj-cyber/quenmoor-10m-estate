// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoLedgerByLedgerNo returns every emea cargo ledger matching the ledger no.
func (s *Store) FindEmeaCargoLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaCargoLedger, error) {
	const q = `SELECT ledger_no, cargo_ref, peril_code, surveyor_ref, port_of_loading, settlement_date
		FROM qnm.emea_cargo_ledger WHERE ledger_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoLedger
	for rows.Next() {
		var r EmeaCargoLedger
		if err := rows.Scan(&r.LedgerNo, &r.CargoRef, &r.PerilCode, &r.SurveyorRef, &r.PortOfLoading, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoLedgerWithinAuthority3 enriches emea cargo ledger for the nightly close.
func IsEmeaCargoLedgerWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLedgerWithinLimit2 validates emea cargo ledger so finance can reconcile.
func IsEmeaCargoLedgerWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoLedgerByCargoClass returns every emea cargo ledger matching the cargo class.
func (s *Store) FindEmeaCargoLedgerByCargoClass(ctx context.Context, cargoClass string) ([]EmeaCargoLedger, error) {
	const q = `SELECT ledger_no, cargo_ref, peril_code, surveyor_ref, port_of_loading, settlement_date
		FROM qnm.emea_cargo_ledger WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoLedgerByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoLedger
	for rows.Next() {
		var r EmeaCargoLedger
		if err := rows.Scan(&r.LedgerNo, &r.CargoRef, &r.PerilCode, &r.SurveyorRef, &r.PortOfLoading, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoLedgerWithinAuthority4 reconciles emea cargo ledger so finance can reconcile.
func IsEmeaCargoLedgerWithinAuthority4(amount float64, ceiling float64) bool {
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

