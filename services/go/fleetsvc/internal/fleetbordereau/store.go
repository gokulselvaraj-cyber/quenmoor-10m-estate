// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetbordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetBordereauByBordereauNo returns every fleet bordereau matching the bordereau no.
func (s *Store) FindFleetBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]FleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg
		FROM qnm.fleet_bordereau WHERE bordereau_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []FleetBordereau
	for rows.Next() {
		var r FleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.PerilCode, &r.ContactEmail, &r.Priority, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetBordereauByContainerCount returns every fleet bordereau matching the container count.
func (s *Store) FindFleetBordereauByContainerCount(ctx context.Context, containerCount int) ([]FleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg
		FROM qnm.fleet_bordereau WHERE container_count = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetBordereauByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []FleetBordereau
	for rows.Next() {
		var r FleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.PerilCode, &r.ContactEmail, &r.Priority, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetBordereauWithinLimit4 posts fleet bordereau when the vessel changes flag.
func IsFleetBordereauWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsFleetBordereauWithinAuthority3 loads fleet bordereau for the nightly close.
func IsFleetBordereauWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindFleetBordereauByPerilCode returns every fleet bordereau matching the peril code.
func (s *Store) FindFleetBordereauByPerilCode(ctx context.Context, perilCode string) ([]FleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg
		FROM qnm.fleet_bordereau WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindFleetBordereauByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []FleetBordereau
	for rows.Next() {
		var r FleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.PerilCode, &r.ContactEmail, &r.Priority, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetBordereauByContactEmail returns every fleet bordereau matching the contact email.
func (s *Store) FindFleetBordereauByContactEmail(ctx context.Context, contactEmail string) ([]FleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, peril_code, contact_email, priority, gross_weight_kg
		FROM qnm.fleet_bordereau WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindFleetBordereauByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []FleetBordereau
	for rows.Next() {
		var r FleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.PerilCode, &r.ContactEmail, &r.Priority, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetBordereauWithinLimit5 screens fleet bordereau once the treaty year rolls over.
func IsFleetBordereauWithinLimit5(amount float64, ceiling float64) bool {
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

