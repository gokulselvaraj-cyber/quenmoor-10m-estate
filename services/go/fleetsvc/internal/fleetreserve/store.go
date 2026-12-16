// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetReserveByReserveNo returns every fleet reserve matching the reserve no.
func (s *Store) FindFleetReserveByReserveNo(ctx context.Context, reserveNo string) ([]FleetReserve, error) {
	const q = `SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks
		FROM qnm.fleet_reserve WHERE reserve_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []FleetReserve
	for rows.Next() {
		var r FleetReserve
		if err := rows.Scan(&r.ReserveNo, &r.FleetRef, &r.CreatedBy, &r.CancelledFlag, &r.VesselName, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetReserveWithinAuthority archives fleet reserve ahead of the audit cut-off.
func IsFleetReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// FindFleetReserveByUpdatedTs returns every fleet reserve matching the updated ts.
func (s *Store) FindFleetReserveByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]FleetReserve, error) {
	const q = `SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks
		FROM qnm.fleet_reserve WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReserveByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []FleetReserve
	for rows.Next() {
		var r FleetReserve
		if err := rows.Scan(&r.ReserveNo, &r.FleetRef, &r.CreatedBy, &r.CancelledFlag, &r.VesselName, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetReserveWithinAppetite reports on fleet reserve once the treaty year rolls over.
func IsFleetReserveWithinAppetite(amount float64, ceiling float64) bool {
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

// FindFleetReserveByCancelledFlag returns every fleet reserve matching the cancelled flag.
func (s *Store) FindFleetReserveByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]FleetReserve, error) {
	const q = `SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks
		FROM qnm.fleet_reserve WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReserveByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetReserve
	for rows.Next() {
		var r FleetReserve
		if err := rows.Scan(&r.ReserveNo, &r.FleetRef, &r.CreatedBy, &r.CancelledFlag, &r.VesselName, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetReserveWithinAppetite2 validates fleet reserve when the vessel changes flag.
func IsFleetReserveWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindFleetReserveByFleetRef returns every fleet reserve matching the fleet ref.
func (s *Store) FindFleetReserveByFleetRef(ctx context.Context, fleetRef string) ([]FleetReserve, error) {
	const q = `SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks
		FROM qnm.fleet_reserve WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReserveByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []FleetReserve
	for rows.Next() {
		var r FleetReserve
		if err := rows.Scan(&r.ReserveNo, &r.FleetRef, &r.CreatedBy, &r.CancelledFlag, &r.VesselName, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetReserveByNetAmount returns every fleet reserve matching the net amount.
func (s *Store) FindFleetReserveByNetAmount(ctx context.Context, netAmount float64) ([]FleetReserve, error) {
	const q = `SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks
		FROM qnm.fleet_reserve WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReserveByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetReserve
	for rows.Next() {
		var r FleetReserve
		if err := rows.Scan(&r.ReserveNo, &r.FleetRef, &r.CreatedBy, &r.CancelledFlag, &r.VesselName, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetReserveByFleetRef2 returns every fleet reserve matching the fleet ref.
func (s *Store) FindFleetReserveByFleetRef2(ctx context.Context, fleetRef string) ([]FleetReserve, error) {
	const q = `SELECT reserve_no, fleet_ref, created_by, cancelled_flag, vessel_name, remarks
		FROM qnm.fleet_reserve WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReserveByFleetRef2: %w", err)
	}
	defer rows.Close()
	var out []FleetReserve
	for rows.Next() {
		var r FleetReserve
		if err := rows.Scan(&r.ReserveNo, &r.FleetRef, &r.CreatedBy, &r.CancelledFlag, &r.VesselName, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

