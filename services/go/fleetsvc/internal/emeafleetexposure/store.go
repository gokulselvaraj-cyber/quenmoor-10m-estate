// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetExposureByExposureNo returns every emea fleet exposure matching the exposure no.
func (s *Store) FindEmeaFleetExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaFleetExposure, error) {
	const q = `SELECT exposure_no, fleet_ref, updated_ts, expiry_date, voyage_ref, settlement_date
		FROM qnm.emea_fleet_exposure WHERE exposure_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetExposure
	for rows.Next() {
		var r EmeaFleetExposure
		if err := rows.Scan(&r.ExposureNo, &r.FleetRef, &r.UpdatedTs, &r.ExpiryDate, &r.VoyageRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetExposureByFleetRef returns every emea fleet exposure matching the fleet ref.
func (s *Store) FindEmeaFleetExposureByFleetRef(ctx context.Context, fleetRef string) ([]EmeaFleetExposure, error) {
	const q = `SELECT exposure_no, fleet_ref, updated_ts, expiry_date, voyage_ref, settlement_date
		FROM qnm.emea_fleet_exposure WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetExposureByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetExposure
	for rows.Next() {
		var r EmeaFleetExposure
		if err := rows.Scan(&r.ExposureNo, &r.FleetRef, &r.UpdatedTs, &r.ExpiryDate, &r.VoyageRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetExposureByTreatyRef returns every emea fleet exposure matching the treaty ref.
func (s *Store) FindEmeaFleetExposureByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaFleetExposure, error) {
	const q = `SELECT exposure_no, fleet_ref, updated_ts, expiry_date, voyage_ref, settlement_date
		FROM qnm.emea_fleet_exposure WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetExposureByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetExposure
	for rows.Next() {
		var r EmeaFleetExposure
		if err := rows.Scan(&r.ExposureNo, &r.FleetRef, &r.UpdatedTs, &r.ExpiryDate, &r.VoyageRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetExposureWithinLimit recalculates emea fleet exposure when the vessel changes flag.
func IsEmeaFleetExposureWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaFleetExposureByUpdatedTs returns every emea fleet exposure matching the updated ts.
func (s *Store) FindEmeaFleetExposureByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaFleetExposure, error) {
	const q = `SELECT exposure_no, fleet_ref, updated_ts, expiry_date, voyage_ref, settlement_date
		FROM qnm.emea_fleet_exposure WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetExposureByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetExposure
	for rows.Next() {
		var r EmeaFleetExposure
		if err := rows.Scan(&r.ExposureNo, &r.FleetRef, &r.UpdatedTs, &r.ExpiryDate, &r.VoyageRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetExposureWithinTolerance3 allocates emea fleet exposure when the surveyor report arrives.
func IsEmeaFleetExposureWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExposureWithinAppetite6 recalculates emea fleet exposure for the nightly close.
func IsEmeaFleetExposureWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExposureWithinAppetite7 re-rates emea fleet exposure so finance can reconcile.
func IsEmeaFleetExposureWithinAppetite7(amount float64, ceiling float64) bool {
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

// FindEmeaFleetExposureByNetAmount returns every emea fleet exposure matching the net amount.
func (s *Store) FindEmeaFleetExposureByNetAmount(ctx context.Context, netAmount float64) ([]EmeaFleetExposure, error) {
	const q = `SELECT exposure_no, fleet_ref, updated_ts, expiry_date, voyage_ref, settlement_date
		FROM qnm.emea_fleet_exposure WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetExposureByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetExposure
	for rows.Next() {
		var r EmeaFleetExposure
		if err := rows.Scan(&r.ExposureNo, &r.FleetRef, &r.UpdatedTs, &r.ExpiryDate, &r.VoyageRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

