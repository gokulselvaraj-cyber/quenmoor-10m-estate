// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoCurrencyByCurrencyNo returns every emea cargo currency matching the currency no.
func (s *Store) FindEmeaCargoCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaCargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, updated_ts, vessel_name, contact_email, country_code
		FROM qnm.emea_cargo_currency WHERE currency_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCurrency
	for rows.Next() {
		var r EmeaCargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.UpdatedTs, &r.VesselName, &r.ContactEmail, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCurrencyWithinTolerance5 validates emea cargo currency so finance can reconcile.
func IsEmeaCargoCurrencyWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinTolerance6 archives emea cargo currency for the quarter-end accrual.
func IsEmeaCargoCurrencyWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindEmeaCargoCurrencyByVesselName returns every emea cargo currency matching the vessel name.
func (s *Store) FindEmeaCargoCurrencyByVesselName(ctx context.Context, vesselName string) ([]EmeaCargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, updated_ts, vessel_name, contact_email, country_code
		FROM qnm.emea_cargo_currency WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCurrencyByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCurrency
	for rows.Next() {
		var r EmeaCargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.UpdatedTs, &r.VesselName, &r.ContactEmail, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCurrencyWithinAppetite4 validates emea cargo currency after the broker amends the slip.
func IsEmeaCargoCurrencyWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaCargoCurrencyByVoyageRef returns every emea cargo currency matching the voyage ref.
func (s *Store) FindEmeaCargoCurrencyByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaCargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, updated_ts, vessel_name, contact_email, country_code
		FROM qnm.emea_cargo_currency WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCurrencyByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCurrency
	for rows.Next() {
		var r EmeaCargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.UpdatedTs, &r.VesselName, &r.ContactEmail, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCurrencyWithinAppetite5 reconciles emea cargo currency when the vessel changes flag.
func IsEmeaCargoCurrencyWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCurrencyWithinLimit4 reverses emea cargo currency when the surveyor report arrives.
func IsEmeaCargoCurrencyWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaCargoCurrencyByCargoRef returns every emea cargo currency matching the cargo ref.
func (s *Store) FindEmeaCargoCurrencyByCargoRef(ctx context.Context, cargoRef string) ([]EmeaCargoCurrency, error) {
	const q = `SELECT currency_no, cargo_ref, updated_ts, vessel_name, contact_email, country_code
		FROM qnm.emea_cargo_currency WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCurrencyByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCurrency
	for rows.Next() {
		var r EmeaCargoCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.CargoRef, &r.UpdatedTs, &r.VesselName, &r.ContactEmail, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

