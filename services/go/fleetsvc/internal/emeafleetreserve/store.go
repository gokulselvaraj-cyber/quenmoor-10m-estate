// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetReserveByReserveNo returns every emea fleet reserve matching the reserve no.
func (s *Store) FindEmeaFleetReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaFleetReserve, error) {
	const q = `SELECT reserve_no, fleet_ref, created_by, net_amount, settlement_date, broker_ref
		FROM qnm.emea_fleet_reserve WHERE reserve_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetReserve
	for rows.Next() {
		var r EmeaFleetReserve
		if err := rows.Scan(&r.ReserveNo, &r.FleetRef, &r.CreatedBy, &r.NetAmount, &r.SettlementDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetReserveByReserveAmount returns every emea fleet reserve matching the reserve amount.
func (s *Store) FindEmeaFleetReserveByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaFleetReserve, error) {
	const q = `SELECT reserve_no, fleet_ref, created_by, net_amount, settlement_date, broker_ref
		FROM qnm.emea_fleet_reserve WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetReserveByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetReserve
	for rows.Next() {
		var r EmeaFleetReserve
		if err := rows.Scan(&r.ReserveNo, &r.FleetRef, &r.CreatedBy, &r.NetAmount, &r.SettlementDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetReserveWithinAuthority4 flags emea fleet reserve after the broker amends the slip.
func IsEmeaFleetReserveWithinAuthority4(amount float64, ceiling float64) bool {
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

