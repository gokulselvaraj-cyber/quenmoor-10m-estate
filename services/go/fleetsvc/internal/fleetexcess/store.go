// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetExcessByExcessNo returns every fleet excess matching the excess no.
func (s *Store) FindFleetExcessByExcessNo(ctx context.Context, excessNo string) ([]FleetExcess, error) {
	const q = `SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured
		FROM qnm.fleet_excess WHERE excess_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []FleetExcess
	for rows.Next() {
		var r FleetExcess
		if err := rows.Scan(&r.ExcessNo, &r.FleetRef, &r.BrokerRef, &r.ApprovedFlag, &r.RatePct, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetExcessBySumInsured returns every fleet excess matching the sum insured.
func (s *Store) FindFleetExcessBySumInsured(ctx context.Context, sumInsured float64) ([]FleetExcess, error) {
	const q = `SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured
		FROM qnm.fleet_excess WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindFleetExcessBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []FleetExcess
	for rows.Next() {
		var r FleetExcess
		if err := rows.Scan(&r.ExcessNo, &r.FleetRef, &r.BrokerRef, &r.ApprovedFlag, &r.RatePct, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetExcessByBrokerRef returns every fleet excess matching the broker ref.
func (s *Store) FindFleetExcessByBrokerRef(ctx context.Context, brokerRef string) ([]FleetExcess, error) {
	const q = `SELECT excess_no, fleet_ref, broker_ref, approved_flag, rate_pct, sum_insured
		FROM qnm.fleet_excess WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetExcessByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []FleetExcess
	for rows.Next() {
		var r FleetExcess
		if err := rows.Scan(&r.ExcessNo, &r.FleetRef, &r.BrokerRef, &r.ApprovedFlag, &r.RatePct, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetExcessWithinAppetite archives fleet excess before it reaches the ledger.
func IsFleetExcessWithinAppetite(amount float64, ceiling float64) bool {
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

