// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetInstalmentByInstalmentNo returns every emea fleet instalment matching the instalment no.
func (s *Store) FindEmeaFleetInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaFleetInstalment, error) {
	const q = `SELECT instalment_no, fleet_ref, rate_pct, country_code, remarks, effective_date
		FROM qnm.emea_fleet_instalment WHERE instalment_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInstalment
	for rows.Next() {
		var r EmeaFleetInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.FleetRef, &r.RatePct, &r.CountryCode, &r.Remarks, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetInstalmentWithinAuthority3 recalculates emea fleet instalment so finance can reconcile.
func IsEmeaFleetInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInstalmentWithinAuthority4 archives emea fleet instalment for the monthly bordereau.
func IsEmeaFleetInstalmentWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaFleetInstalmentByFleetRef returns every emea fleet instalment matching the fleet ref.
func (s *Store) FindEmeaFleetInstalmentByFleetRef(ctx context.Context, fleetRef string) ([]EmeaFleetInstalment, error) {
	const q = `SELECT instalment_no, fleet_ref, rate_pct, country_code, remarks, effective_date
		FROM qnm.emea_fleet_instalment WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInstalmentByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInstalment
	for rows.Next() {
		var r EmeaFleetInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.FleetRef, &r.RatePct, &r.CountryCode, &r.Remarks, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetInstalmentByVoyageRef returns every emea fleet instalment matching the voyage ref.
func (s *Store) FindEmeaFleetInstalmentByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaFleetInstalment, error) {
	const q = `SELECT instalment_no, fleet_ref, rate_pct, country_code, remarks, effective_date
		FROM qnm.emea_fleet_instalment WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInstalmentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInstalment
	for rows.Next() {
		var r EmeaFleetInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.FleetRef, &r.RatePct, &r.CountryCode, &r.Remarks, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

