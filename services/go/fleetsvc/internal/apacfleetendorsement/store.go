// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac fleet endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetEndorsementByEndorsementNo returns every apac fleet endorsement matching the endorsement no.
func (s *Store) FindApacFleetEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]ApacFleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, created_by, gross_weight_kg, insured_name, expiry_date
		FROM qnm.apac_fleet_endorsement WHERE endorsement_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetEndorsement
	for rows.Next() {
		var r ApacFleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.CreatedBy, &r.GrossWeightKg, &r.InsuredName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetEndorsementWithinLimit archives apac fleet endorsement after the broker amends the slip.
func IsApacFleetEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// FindApacFleetEndorsementByCargoClass returns every apac fleet endorsement matching the cargo class.
func (s *Store) FindApacFleetEndorsementByCargoClass(ctx context.Context, cargoClass string) ([]ApacFleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, created_by, gross_weight_kg, insured_name, expiry_date
		FROM qnm.apac_fleet_endorsement WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetEndorsementByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetEndorsement
	for rows.Next() {
		var r ApacFleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.CreatedBy, &r.GrossWeightKg, &r.InsuredName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetEndorsementByCargoClass2 returns every apac fleet endorsement matching the cargo class.
func (s *Store) FindApacFleetEndorsementByCargoClass2(ctx context.Context, cargoClass string) ([]ApacFleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, created_by, gross_weight_kg, insured_name, expiry_date
		FROM qnm.apac_fleet_endorsement WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetEndorsementByCargoClass2: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetEndorsement
	for rows.Next() {
		var r ApacFleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.CreatedBy, &r.GrossWeightKg, &r.InsuredName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetEndorsementByCurrencyCode returns every apac fleet endorsement matching the currency code.
func (s *Store) FindApacFleetEndorsementByCurrencyCode(ctx context.Context, currencyCode string) ([]ApacFleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, created_by, gross_weight_kg, insured_name, expiry_date
		FROM qnm.apac_fleet_endorsement WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetEndorsementByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetEndorsement
	for rows.Next() {
		var r ApacFleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.CreatedBy, &r.GrossWeightKg, &r.InsuredName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

