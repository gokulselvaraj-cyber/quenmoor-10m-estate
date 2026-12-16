// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transithold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitHoldByHoldNo returns every transit hold matching the hold no.
func (s *Store) FindTransitHoldByHoldNo(ctx context.Context, holdNo string) ([]TransitHold, error) {
	const q = `SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts
		FROM qnm.transit_hold WHERE hold_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []TransitHold
	for rows.Next() {
		var r TransitHold
		if err := rows.Scan(&r.HoldNo, &r.TransitRef, &r.SurveyorRef, &r.PortOfDischarge, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitHoldWithinTolerance3 allocates transit hold when the vessel changes flag.
func IsTransitHoldWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsTransitHoldWithinTolerance4 reverses transit hold for the claims handler queue.
func IsTransitHoldWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindTransitHoldByCreatedTs returns every transit hold matching the created ts.
func (s *Store) FindTransitHoldByCreatedTs(ctx context.Context, createdTs time.Time) ([]TransitHold, error) {
	const q = `SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts
		FROM qnm.transit_hold WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindTransitHoldByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []TransitHold
	for rows.Next() {
		var r TransitHold
		if err := rows.Scan(&r.HoldNo, &r.TransitRef, &r.SurveyorRef, &r.PortOfDischarge, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitHoldByVesselName returns every transit hold matching the vessel name.
func (s *Store) FindTransitHoldByVesselName(ctx context.Context, vesselName string) ([]TransitHold, error) {
	const q = `SELECT hold_no, transit_ref, surveyor_ref, port_of_discharge, currency_code, updated_ts
		FROM qnm.transit_hold WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindTransitHoldByVesselName: %w", err)
	}
	defer rows.Close()
	var out []TransitHold
	for rows.Next() {
		var r TransitHold
		if err := rows.Scan(&r.HoldNo, &r.TransitRef, &r.SurveyorRef, &r.PortOfDischarge, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

