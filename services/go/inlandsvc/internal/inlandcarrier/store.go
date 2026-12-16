// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandCarrierByCarrierNo returns every inland carrier matching the carrier no.
func (s *Store) FindInlandCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]InlandCarrier, error) {
	const q = `SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email
		FROM qnm.inland_carrier WHERE carrier_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []InlandCarrier
	for rows.Next() {
		var r InlandCarrier
		if err := rows.Scan(&r.CarrierNo, &r.InlandRef, &r.GrossWeightKg, &r.Priority, &r.VoyageRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCarrierWithinAuthority reconciles inland carrier when the surveyor report arrives.
func IsInlandCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandCarrierWithinAppetite2 reconciles inland carrier for the monthly bordereau.
func IsInlandCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindInlandCarrierByGrossWeightKg returns every inland carrier matching the gross weight kg.
func (s *Store) FindInlandCarrierByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]InlandCarrier, error) {
	const q = `SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email
		FROM qnm.inland_carrier WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCarrierByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []InlandCarrier
	for rows.Next() {
		var r InlandCarrier
		if err := rows.Scan(&r.CarrierNo, &r.InlandRef, &r.GrossWeightKg, &r.Priority, &r.VoyageRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCarrierWithinTolerance approves inland carrier for the monthly bordereau.
func IsInlandCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandCarrierWithinAuthority2 archives inland carrier after the broker amends the slip.
func IsInlandCarrierWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandCarrierWithinAppetite3 archives inland carrier ahead of the audit cut-off.
func IsInlandCarrierWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindInlandCarrierByUpdatedTs returns every inland carrier matching the updated ts.
func (s *Store) FindInlandCarrierByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]InlandCarrier, error) {
	const q = `SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email
		FROM qnm.inland_carrier WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCarrierByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []InlandCarrier
	for rows.Next() {
		var r InlandCarrier
		if err := rows.Scan(&r.CarrierNo, &r.InlandRef, &r.GrossWeightKg, &r.Priority, &r.VoyageRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandCarrierByCarrierNo2 returns every inland carrier matching the carrier no.
func (s *Store) FindInlandCarrierByCarrierNo2(ctx context.Context, carrierNo string) ([]InlandCarrier, error) {
	const q = `SELECT carrier_no, inland_ref, gross_weight_kg, priority, voyage_ref, contact_email
		FROM qnm.inland_carrier WHERE carrier_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCarrierByCarrierNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandCarrier
	for rows.Next() {
		var r InlandCarrier
		if err := rows.Scan(&r.CarrierNo, &r.InlandRef, &r.GrossWeightKg, &r.Priority, &r.VoyageRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

