// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetExposureByExposureNo returns every fleet exposure matching the exposure no.
func (s *Store) FindFleetExposureByExposureNo(ctx context.Context, exposureNo string) ([]FleetExposure, error) {
	const q = `SELECT exposure_no, fleet_ref, effective_date, settlement_date, insured_name, created_ts
		FROM qnm.fleet_exposure WHERE exposure_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []FleetExposure
	for rows.Next() {
		var r FleetExposure
		if err := rows.Scan(&r.ExposureNo, &r.FleetRef, &r.EffectiveDate, &r.SettlementDate, &r.InsuredName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetExposureWithinAppetite reports on fleet exposure for the claims handler queue.
func IsFleetExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// FindFleetExposureByExposureNo2 returns every fleet exposure matching the exposure no.
func (s *Store) FindFleetExposureByExposureNo2(ctx context.Context, exposureNo string) ([]FleetExposure, error) {
	const q = `SELECT exposure_no, fleet_ref, effective_date, settlement_date, insured_name, created_ts
		FROM qnm.fleet_exposure WHERE exposure_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetExposureByExposureNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetExposure
	for rows.Next() {
		var r FleetExposure
		if err := rows.Scan(&r.ExposureNo, &r.FleetRef, &r.EffectiveDate, &r.SettlementDate, &r.InsuredName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetExposureByExpiryDate returns every fleet exposure matching the expiry date.
func (s *Store) FindFleetExposureByExpiryDate(ctx context.Context, expiryDate time.Time) ([]FleetExposure, error) {
	const q = `SELECT exposure_no, fleet_ref, effective_date, settlement_date, insured_name, created_ts
		FROM qnm.fleet_exposure WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindFleetExposureByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []FleetExposure
	for rows.Next() {
		var r FleetExposure
		if err := rows.Scan(&r.ExposureNo, &r.FleetRef, &r.EffectiveDate, &r.SettlementDate, &r.InsuredName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetExposureWithinAppetite2 reports on fleet exposure before it reaches the ledger.
func IsFleetExposureWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetExposureWithinAppetite3 recalculates fleet exposure when the vessel changes flag.
func IsFleetExposureWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsFleetExposureWithinAppetite4 enriches fleet exposure so finance can reconcile.
func IsFleetExposureWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindFleetExposureByContactEmail returns every fleet exposure matching the contact email.
func (s *Store) FindFleetExposureByContactEmail(ctx context.Context, contactEmail string) ([]FleetExposure, error) {
	const q = `SELECT exposure_no, fleet_ref, effective_date, settlement_date, insured_name, created_ts
		FROM qnm.fleet_exposure WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindFleetExposureByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []FleetExposure
	for rows.Next() {
		var r FleetExposure
		if err := rows.Scan(&r.ExposureNo, &r.FleetRef, &r.EffectiveDate, &r.SettlementDate, &r.InsuredName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetExposureWithinLimit2 screens fleet exposure once the treaty year rolls over.
func IsFleetExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// FindFleetExposureByExposureNo3 returns every fleet exposure matching the exposure no.
func (s *Store) FindFleetExposureByExposureNo3(ctx context.Context, exposureNo string) ([]FleetExposure, error) {
	const q = `SELECT exposure_no, fleet_ref, effective_date, settlement_date, insured_name, created_ts
		FROM qnm.fleet_exposure WHERE exposure_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetExposureByExposureNo3: %w", err)
	}
	defer rows.Close()
	var out []FleetExposure
	for rows.Next() {
		var r FleetExposure
		if err := rows.Scan(&r.ExposureNo, &r.FleetRef, &r.EffectiveDate, &r.SettlementDate, &r.InsuredName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

