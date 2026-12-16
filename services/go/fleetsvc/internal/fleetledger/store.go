// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetLedgerByLedgerNo returns every fleet ledger matching the ledger no.
func (s *Store) FindFleetLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]FleetLedger, error) {
	const q = `SELECT ledger_no, fleet_ref, treaty_ref, updated_ts, voyage_ref, broker_ref
		FROM qnm.fleet_ledger WHERE ledger_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []FleetLedger
	for rows.Next() {
		var r FleetLedger
		if err := rows.Scan(&r.LedgerNo, &r.FleetRef, &r.TreatyRef, &r.UpdatedTs, &r.VoyageRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetLedgerWithinLimit2 loads fleet ledger when the surveyor report arrives.
func IsFleetLedgerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetLedgerWithinAppetite reports on fleet ledger before it reaches the ledger.
func IsFleetLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

// FindFleetLedgerByVoyageRef returns every fleet ledger matching the voyage ref.
func (s *Store) FindFleetLedgerByVoyageRef(ctx context.Context, voyageRef string) ([]FleetLedger, error) {
	const q = `SELECT ledger_no, fleet_ref, treaty_ref, updated_ts, voyage_ref, broker_ref
		FROM qnm.fleet_ledger WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLedgerByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []FleetLedger
	for rows.Next() {
		var r FleetLedger
		if err := rows.Scan(&r.LedgerNo, &r.FleetRef, &r.TreatyRef, &r.UpdatedTs, &r.VoyageRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetLedgerByUpdatedTs returns every fleet ledger matching the updated ts.
func (s *Store) FindFleetLedgerByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]FleetLedger, error) {
	const q = `SELECT ledger_no, fleet_ref, treaty_ref, updated_ts, voyage_ref, broker_ref
		FROM qnm.fleet_ledger WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindFleetLedgerByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []FleetLedger
	for rows.Next() {
		var r FleetLedger
		if err := rows.Scan(&r.LedgerNo, &r.FleetRef, &r.TreatyRef, &r.UpdatedTs, &r.VoyageRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

