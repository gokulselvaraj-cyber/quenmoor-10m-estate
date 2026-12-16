// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetrate

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads fleet rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetRateByRateNo returns every fleet rate matching the rate no.
func (s *Store) FindFleetRateByRateNo(ctx context.Context, rateNo string) ([]FleetRate, error) {
	const q = `SELECT rate_no, fleet_ref, updated_ts, insured_name, deductible_amount, line_count
		FROM qnm.fleet_rate WHERE rate_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []FleetRate
	for rows.Next() {
		var r FleetRate
		if err := rows.Scan(&r.RateNo, &r.FleetRef, &r.UpdatedTs, &r.InsuredName, &r.DeductibleAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetRateByFleetRef returns every fleet rate matching the fleet ref.
func (s *Store) FindFleetRateByFleetRef(ctx context.Context, fleetRef string) ([]FleetRate, error) {
	const q = `SELECT rate_no, fleet_ref, updated_ts, insured_name, deductible_amount, line_count
		FROM qnm.fleet_rate WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRateByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []FleetRate
	for rows.Next() {
		var r FleetRate
		if err := rows.Scan(&r.RateNo, &r.FleetRef, &r.UpdatedTs, &r.InsuredName, &r.DeductibleAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

