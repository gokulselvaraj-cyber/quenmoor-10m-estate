// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineExcessByExcessNo returns every marine excess matching the excess no.
func (s *Store) FindMarineExcessByExcessNo(ctx context.Context, excessNo string) ([]MarineExcess, error) {
	const q = `SELECT excess_no, marine_ref, line_count, settlement_date, port_of_discharge, vessel_name
		FROM qnm.marine_excess WHERE excess_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []MarineExcess
	for rows.Next() {
		var r MarineExcess
		if err := rows.Scan(&r.ExcessNo, &r.MarineRef, &r.LineCount, &r.SettlementDate, &r.PortOfDischarge, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineExcessByReserveAmount returns every marine excess matching the reserve amount.
func (s *Store) FindMarineExcessByReserveAmount(ctx context.Context, reserveAmount float64) ([]MarineExcess, error) {
	const q = `SELECT excess_no, marine_ref, line_count, settlement_date, port_of_discharge, vessel_name
		FROM qnm.marine_excess WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExcessByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineExcess
	for rows.Next() {
		var r MarineExcess
		if err := rows.Scan(&r.ExcessNo, &r.MarineRef, &r.LineCount, &r.SettlementDate, &r.PortOfDischarge, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineExcessWithinAppetite3 reports on marine excess once the treaty year rolls over.
func IsMarineExcessWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindMarineExcessByReserveAmount2 returns every marine excess matching the reserve amount.
func (s *Store) FindMarineExcessByReserveAmount2(ctx context.Context, reserveAmount float64) ([]MarineExcess, error) {
	const q = `SELECT excess_no, marine_ref, line_count, settlement_date, port_of_discharge, vessel_name
		FROM qnm.marine_excess WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExcessByReserveAmount2: %w", err)
	}
	defer rows.Close()
	var out []MarineExcess
	for rows.Next() {
		var r MarineExcess
		if err := rows.Scan(&r.ExcessNo, &r.MarineRef, &r.LineCount, &r.SettlementDate, &r.PortOfDischarge, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineExcessWithinTolerance4 screens marine excess before it reaches the ledger.
func IsMarineExcessWithinTolerance4(amount float64, ceiling float64) bool {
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

