// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleethold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetHoldByHoldNo returns every emea fleet hold matching the hold no.
func (s *Store) FindEmeaFleetHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaFleetHold, error) {
	const q = `SELECT hold_no, fleet_ref, gross_amount, sum_insured, net_amount, treaty_ref
		FROM qnm.emea_fleet_hold WHERE hold_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetHold
	for rows.Next() {
		var r EmeaFleetHold
		if err := rows.Scan(&r.HoldNo, &r.FleetRef, &r.GrossAmount, &r.SumInsured, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetHoldByPerilCode returns every emea fleet hold matching the peril code.
func (s *Store) FindEmeaFleetHoldByPerilCode(ctx context.Context, perilCode string) ([]EmeaFleetHold, error) {
	const q = `SELECT hold_no, fleet_ref, gross_amount, sum_insured, net_amount, treaty_ref
		FROM qnm.emea_fleet_hold WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetHoldByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetHold
	for rows.Next() {
		var r EmeaFleetHold
		if err := rows.Scan(&r.HoldNo, &r.FleetRef, &r.GrossAmount, &r.SumInsured, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetHoldByUpdatedTs returns every emea fleet hold matching the updated ts.
func (s *Store) FindEmeaFleetHoldByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaFleetHold, error) {
	const q = `SELECT hold_no, fleet_ref, gross_amount, sum_insured, net_amount, treaty_ref
		FROM qnm.emea_fleet_hold WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetHoldByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetHold
	for rows.Next() {
		var r EmeaFleetHold
		if err := rows.Scan(&r.HoldNo, &r.FleetRef, &r.GrossAmount, &r.SumInsured, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetHoldByFleetRef returns every emea fleet hold matching the fleet ref.
func (s *Store) FindEmeaFleetHoldByFleetRef(ctx context.Context, fleetRef string) ([]EmeaFleetHold, error) {
	const q = `SELECT hold_no, fleet_ref, gross_amount, sum_insured, net_amount, treaty_ref
		FROM qnm.emea_fleet_hold WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetHoldByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetHold
	for rows.Next() {
		var r EmeaFleetHold
		if err := rows.Scan(&r.HoldNo, &r.FleetRef, &r.GrossAmount, &r.SumInsured, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetHoldWithinTolerance3 flags emea fleet hold ahead of the audit cut-off.
func IsEmeaFleetHoldWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetHoldWithinAppetite2 extracts emea fleet hold so finance can reconcile.
func IsEmeaFleetHoldWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetHoldWithinAppetite3 loads emea fleet hold ahead of the audit cut-off.
func IsEmeaFleetHoldWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetHoldWithinAuthority3 allocates emea fleet hold for the nightly close.
func IsEmeaFleetHoldWithinAuthority3(amount float64, ceiling float64) bool {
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

