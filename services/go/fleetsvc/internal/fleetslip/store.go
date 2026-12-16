// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetSlipBySlipNo returns every fleet slip matching the slip no.
func (s *Store) FindFleetSlipBySlipNo(ctx context.Context, slipNo string) ([]FleetSlip, error) {
	const q = `SELECT slip_no, fleet_ref, voyage_ref, rate_pct, line_count, container_count
		FROM qnm.fleet_slip WHERE slip_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []FleetSlip
	for rows.Next() {
		var r FleetSlip
		if err := rows.Scan(&r.SlipNo, &r.FleetRef, &r.VoyageRef, &r.RatePct, &r.LineCount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetSlipWithinLimit3 recalculates fleet slip ahead of the audit cut-off.
func IsFleetSlipWithinLimit3(amount float64, ceiling float64) bool {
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

// FindFleetSlipByEffectiveDate returns every fleet slip matching the effective date.
func (s *Store) FindFleetSlipByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]FleetSlip, error) {
	const q = `SELECT slip_no, fleet_ref, voyage_ref, rate_pct, line_count, container_count
		FROM qnm.fleet_slip WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSlipByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []FleetSlip
	for rows.Next() {
		var r FleetSlip
		if err := rows.Scan(&r.SlipNo, &r.FleetRef, &r.VoyageRef, &r.RatePct, &r.LineCount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

