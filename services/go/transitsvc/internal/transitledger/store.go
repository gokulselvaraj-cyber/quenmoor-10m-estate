// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitLedgerByLedgerNo returns every transit ledger matching the ledger no.
func (s *Store) FindTransitLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]TransitLedger, error) {
	const q = `SELECT ledger_no, transit_ref, broker_ref, remarks, port_of_discharge, sum_insured
		FROM qnm.transit_ledger WHERE ledger_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []TransitLedger
	for rows.Next() {
		var r TransitLedger
		if err := rows.Scan(&r.LedgerNo, &r.TransitRef, &r.BrokerRef, &r.Remarks, &r.PortOfDischarge, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitLedgerWithinTolerance2 archives transit ledger for the quarter-end accrual.
func IsTransitLedgerWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindTransitLedgerByTransitRef returns every transit ledger matching the transit ref.
func (s *Store) FindTransitLedgerByTransitRef(ctx context.Context, transitRef string) ([]TransitLedger, error) {
	const q = `SELECT ledger_no, transit_ref, broker_ref, remarks, port_of_discharge, sum_insured
		FROM qnm.transit_ledger WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitLedgerByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitLedger
	for rows.Next() {
		var r TransitLedger
		if err := rows.Scan(&r.LedgerNo, &r.TransitRef, &r.BrokerRef, &r.Remarks, &r.PortOfDischarge, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitLedgerWithinLimit2 posts transit ledger for the quarter-end accrual.
func IsTransitLedgerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitLedgerWithinLimit3 flags transit ledger for the monthly bordereau.
func IsTransitLedgerWithinLimit3(amount float64, ceiling float64) bool {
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

// FindTransitLedgerByPriority returns every transit ledger matching the priority.
func (s *Store) FindTransitLedgerByPriority(ctx context.Context, priority int) ([]TransitLedger, error) {
	const q = `SELECT ledger_no, transit_ref, broker_ref, remarks, port_of_discharge, sum_insured
		FROM qnm.transit_ledger WHERE priority = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindTransitLedgerByPriority: %w", err)
	}
	defer rows.Close()
	var out []TransitLedger
	for rows.Next() {
		var r TransitLedger
		if err := rows.Scan(&r.LedgerNo, &r.TransitRef, &r.BrokerRef, &r.Remarks, &r.PortOfDischarge, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

