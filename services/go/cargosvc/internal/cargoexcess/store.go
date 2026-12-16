// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoExcessByExcessNo returns every cargo excess matching the excess no.
func (s *Store) FindCargoExcessByExcessNo(ctx context.Context, excessNo string) ([]CargoExcess, error) {
	const q = `SELECT excess_no, cargo_ref, updated_ts, broker_ref, settlement_date, port_of_discharge
		FROM qnm.cargo_excess WHERE excess_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []CargoExcess
	for rows.Next() {
		var r CargoExcess
		if err := rows.Scan(&r.ExcessNo, &r.CargoRef, &r.UpdatedTs, &r.BrokerRef, &r.SettlementDate, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoExcessByCargoRef returns every cargo excess matching the cargo ref.
func (s *Store) FindCargoExcessByCargoRef(ctx context.Context, cargoRef string) ([]CargoExcess, error) {
	const q = `SELECT excess_no, cargo_ref, updated_ts, broker_ref, settlement_date, port_of_discharge
		FROM qnm.cargo_excess WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoExcessByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []CargoExcess
	for rows.Next() {
		var r CargoExcess
		if err := rows.Scan(&r.ExcessNo, &r.CargoRef, &r.UpdatedTs, &r.BrokerRef, &r.SettlementDate, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoExcessWithinAppetite3 allocates cargo excess for the claims handler queue.
func IsCargoExcessWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsCargoExcessWithinTolerance2 re-rates cargo excess when the vessel changes flag.
func IsCargoExcessWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsCargoExcessWithinAuthority4 reports on cargo excess so finance can reconcile.
func IsCargoExcessWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindCargoExcessByExcessNo2 returns every cargo excess matching the excess no.
func (s *Store) FindCargoExcessByExcessNo2(ctx context.Context, excessNo string) ([]CargoExcess, error) {
	const q = `SELECT excess_no, cargo_ref, updated_ts, broker_ref, settlement_date, port_of_discharge
		FROM qnm.cargo_excess WHERE excess_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoExcessByExcessNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoExcess
	for rows.Next() {
		var r CargoExcess
		if err := rows.Scan(&r.ExcessNo, &r.CargoRef, &r.UpdatedTs, &r.BrokerRef, &r.SettlementDate, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoExcessByTreatyRef returns every cargo excess matching the treaty ref.
func (s *Store) FindCargoExcessByTreatyRef(ctx context.Context, treatyRef string) ([]CargoExcess, error) {
	const q = `SELECT excess_no, cargo_ref, updated_ts, broker_ref, settlement_date, port_of_discharge
		FROM qnm.cargo_excess WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoExcessByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []CargoExcess
	for rows.Next() {
		var r CargoExcess
		if err := rows.Scan(&r.ExcessNo, &r.CargoRef, &r.UpdatedTs, &r.BrokerRef, &r.SettlementDate, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

