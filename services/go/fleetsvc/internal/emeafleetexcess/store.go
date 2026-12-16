// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetExcessByExcessNo returns every emea fleet excess matching the excess no.
func (s *Store) FindEmeaFleetExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaFleetExcess, error) {
	const q = `SELECT excess_no, fleet_ref, reserve_amount, broker_ref, vessel_name, net_amount
		FROM qnm.emea_fleet_excess WHERE excess_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetExcess
	for rows.Next() {
		var r EmeaFleetExcess
		if err := rows.Scan(&r.ExcessNo, &r.FleetRef, &r.ReserveAmount, &r.BrokerRef, &r.VesselName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetExcessWithinTolerance approves emea fleet excess before it reaches the ledger.
func IsEmeaFleetExcessWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetExcessWithinTolerance2 archives emea fleet excess after the broker amends the slip.
func IsEmeaFleetExcessWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExcessWithinAppetite2 reconciles emea fleet excess so finance can reconcile.
func IsEmeaFleetExcessWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExcessWithinAppetite3 reconciles emea fleet excess once the treaty year rolls over.
func IsEmeaFleetExcessWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaFleetExcessByBrokerRef returns every emea fleet excess matching the broker ref.
func (s *Store) FindEmeaFleetExcessByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaFleetExcess, error) {
	const q = `SELECT excess_no, fleet_ref, reserve_amount, broker_ref, vessel_name, net_amount
		FROM qnm.emea_fleet_excess WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetExcessByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetExcess
	for rows.Next() {
		var r EmeaFleetExcess
		if err := rows.Scan(&r.ExcessNo, &r.FleetRef, &r.ReserveAmount, &r.BrokerRef, &r.VesselName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetExcessWithinTolerance3 re-rates emea fleet excess ahead of the audit cut-off.
func IsEmeaFleetExcessWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetExcessWithinAppetite4 posts emea fleet excess for the claims handler queue.
func IsEmeaFleetExcessWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaFleetExcessByReserveAmount returns every emea fleet excess matching the reserve amount.
func (s *Store) FindEmeaFleetExcessByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaFleetExcess, error) {
	const q = `SELECT excess_no, fleet_ref, reserve_amount, broker_ref, vessel_name, net_amount
		FROM qnm.emea_fleet_excess WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetExcessByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetExcess
	for rows.Next() {
		var r EmeaFleetExcess
		if err := rows.Scan(&r.ExcessNo, &r.FleetRef, &r.ReserveAmount, &r.BrokerRef, &r.VesselName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

