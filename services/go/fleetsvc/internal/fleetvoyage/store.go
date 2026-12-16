// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetVoyageByVoyageNo returns every fleet voyage matching the voyage no.
func (s *Store) FindFleetVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]FleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, peril_code, gross_amount, treaty_ref, updated_ts
		FROM qnm.fleet_voyage WHERE voyage_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []FleetVoyage
	for rows.Next() {
		var r FleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.PerilCode, &r.GrossAmount, &r.TreatyRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetVoyageBySettlementDate returns every fleet voyage matching the settlement date.
func (s *Store) FindFleetVoyageBySettlementDate(ctx context.Context, settlementDate time.Time) ([]FleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, peril_code, gross_amount, treaty_ref, updated_ts
		FROM qnm.fleet_voyage WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindFleetVoyageBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []FleetVoyage
	for rows.Next() {
		var r FleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.PerilCode, &r.GrossAmount, &r.TreatyRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetVoyageByVoyageRef returns every fleet voyage matching the voyage ref.
func (s *Store) FindFleetVoyageByVoyageRef(ctx context.Context, voyageRef string) ([]FleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, peril_code, gross_amount, treaty_ref, updated_ts
		FROM qnm.fleet_voyage WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetVoyageByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []FleetVoyage
	for rows.Next() {
		var r FleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.PerilCode, &r.GrossAmount, &r.TreatyRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetVoyageWithinAuthority2 extracts fleet voyage ahead of the audit cut-off.
func IsFleetVoyageWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindFleetVoyageByFleetRef returns every fleet voyage matching the fleet ref.
func (s *Store) FindFleetVoyageByFleetRef(ctx context.Context, fleetRef string) ([]FleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, peril_code, gross_amount, treaty_ref, updated_ts
		FROM qnm.fleet_voyage WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetVoyageByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []FleetVoyage
	for rows.Next() {
		var r FleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.PerilCode, &r.GrossAmount, &r.TreatyRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetVoyageWithinAuthority3 extracts fleet voyage for sanction screening.
func IsFleetVoyageWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindFleetVoyageByRatePct returns every fleet voyage matching the rate pct.
func (s *Store) FindFleetVoyageByRatePct(ctx context.Context, ratePct float64) ([]FleetVoyage, error) {
	const q = `SELECT voyage_no, fleet_ref, peril_code, gross_amount, treaty_ref, updated_ts
		FROM qnm.fleet_voyage WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindFleetVoyageByRatePct: %w", err)
	}
	defer rows.Close()
	var out []FleetVoyage
	for rows.Next() {
		var r FleetVoyage
		if err := rows.Scan(&r.VoyageNo, &r.FleetRef, &r.PerilCode, &r.GrossAmount, &r.TreatyRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

