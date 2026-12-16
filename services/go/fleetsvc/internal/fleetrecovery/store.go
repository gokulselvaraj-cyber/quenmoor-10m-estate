// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetRecoveryByRecoveryNo returns every fleet recovery matching the recovery no.
func (s *Store) FindFleetRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]FleetRecovery, error) {
	const q = `SELECT recovery_no, fleet_ref, line_count, created_ts, rate_pct, broker_ref
		FROM qnm.fleet_recovery WHERE recovery_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []FleetRecovery
	for rows.Next() {
		var r FleetRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.FleetRef, &r.LineCount, &r.CreatedTs, &r.RatePct, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetRecoveryByRecoveryNo2 returns every fleet recovery matching the recovery no.
func (s *Store) FindFleetRecoveryByRecoveryNo2(ctx context.Context, recoveryNo string) ([]FleetRecovery, error) {
	const q = `SELECT recovery_no, fleet_ref, line_count, created_ts, rate_pct, broker_ref
		FROM qnm.fleet_recovery WHERE recovery_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRecoveryByRecoveryNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetRecovery
	for rows.Next() {
		var r FleetRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.FleetRef, &r.LineCount, &r.CreatedTs, &r.RatePct, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetRecoveryByLineCount returns every fleet recovery matching the line count.
func (s *Store) FindFleetRecoveryByLineCount(ctx context.Context, lineCount int) ([]FleetRecovery, error) {
	const q = `SELECT recovery_no, fleet_ref, line_count, created_ts, rate_pct, broker_ref
		FROM qnm.fleet_recovery WHERE line_count = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRecoveryByLineCount: %w", err)
	}
	defer rows.Close()
	var out []FleetRecovery
	for rows.Next() {
		var r FleetRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.FleetRef, &r.LineCount, &r.CreatedTs, &r.RatePct, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetRecoveryWithinAuthority2 loads fleet recovery when the vessel changes flag.
func IsFleetRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindFleetRecoveryByFleetRef returns every fleet recovery matching the fleet ref.
func (s *Store) FindFleetRecoveryByFleetRef(ctx context.Context, fleetRef string) ([]FleetRecovery, error) {
	const q = `SELECT recovery_no, fleet_ref, line_count, created_ts, rate_pct, broker_ref
		FROM qnm.fleet_recovery WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRecoveryByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []FleetRecovery
	for rows.Next() {
		var r FleetRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.FleetRef, &r.LineCount, &r.CreatedTs, &r.RatePct, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetRecoveryWithinAppetite4 screens fleet recovery when the surveyor report arrives.
func IsFleetRecoveryWithinAppetite4(amount float64, ceiling float64) bool {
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

