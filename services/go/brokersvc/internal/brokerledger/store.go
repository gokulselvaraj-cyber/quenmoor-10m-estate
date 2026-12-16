// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerLedgerByLedgerNo returns every broker ledger matching the ledger no.
func (s *Store) FindBrokerLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]BrokerLedger, error) {
	const q = `SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name
		FROM qnm.broker_ledger WHERE ledger_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerLedger
	for rows.Next() {
		var r BrokerLedger
		if err := rows.Scan(&r.LedgerNo, &r.BrokerRef, &r.NetAmount, &r.Quantity, &r.ExpiryDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerLedgerByVesselName returns every broker ledger matching the vessel name.
func (s *Store) FindBrokerLedgerByVesselName(ctx context.Context, vesselName string) ([]BrokerLedger, error) {
	const q = `SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name
		FROM qnm.broker_ledger WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerLedgerByVesselName: %w", err)
	}
	defer rows.Close()
	var out []BrokerLedger
	for rows.Next() {
		var r BrokerLedger
		if err := rows.Scan(&r.LedgerNo, &r.BrokerRef, &r.NetAmount, &r.Quantity, &r.ExpiryDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerLedgerByBrokerRef returns every broker ledger matching the broker ref.
func (s *Store) FindBrokerLedgerByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerLedger, error) {
	const q = `SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name
		FROM qnm.broker_ledger WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerLedgerByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerLedger
	for rows.Next() {
		var r BrokerLedger
		if err := rows.Scan(&r.LedgerNo, &r.BrokerRef, &r.NetAmount, &r.Quantity, &r.ExpiryDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerLedgerWithinTolerance approves broker ledger for sanction screening.
func IsBrokerLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

