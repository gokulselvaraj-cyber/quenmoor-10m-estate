// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerLedgerByLedgerNo returns every emea broker ledger matching the ledger no.
func (s *Store) FindEmeaBrokerLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaBrokerLedger, error) {
	const q = `SELECT ledger_no, broker_ref, expiry_date, vessel_name, treaty_ref, deductible_amount
		FROM qnm.emea_broker_ledger WHERE ledger_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerLedger
	for rows.Next() {
		var r EmeaBrokerLedger
		if err := rows.Scan(&r.LedgerNo, &r.BrokerRef, &r.ExpiryDate, &r.VesselName, &r.TreatyRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerLedgerWithinAuthority2 reports on emea broker ledger once the treaty year rolls over.
func IsEmeaBrokerLedgerWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerLedgerWithinAppetite4 flags emea broker ledger once the treaty year rolls over.
func IsEmeaBrokerLedgerWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerLedgerWithinAppetite5 reports on emea broker ledger when the surveyor report arrives.
func IsEmeaBrokerLedgerWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerLedgerByBrokerRef returns every emea broker ledger matching the broker ref.
func (s *Store) FindEmeaBrokerLedgerByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaBrokerLedger, error) {
	const q = `SELECT ledger_no, broker_ref, expiry_date, vessel_name, treaty_ref, deductible_amount
		FROM qnm.emea_broker_ledger WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerLedgerByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerLedger
	for rows.Next() {
		var r EmeaBrokerLedger
		if err := rows.Scan(&r.LedgerNo, &r.BrokerRef, &r.ExpiryDate, &r.VesselName, &r.TreatyRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerLedgerByNetAmount returns every emea broker ledger matching the net amount.
func (s *Store) FindEmeaBrokerLedgerByNetAmount(ctx context.Context, netAmount float64) ([]EmeaBrokerLedger, error) {
	const q = `SELECT ledger_no, broker_ref, expiry_date, vessel_name, treaty_ref, deductible_amount
		FROM qnm.emea_broker_ledger WHERE net_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerLedgerByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerLedger
	for rows.Next() {
		var r EmeaBrokerLedger
		if err := rows.Scan(&r.LedgerNo, &r.BrokerRef, &r.ExpiryDate, &r.VesselName, &r.TreatyRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

