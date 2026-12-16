// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinemanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineManifestByManifestNo returns every emea marine manifest matching the manifest no.
func (s *Store) FindEmeaMarineManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaMarineManifest, error) {
	const q = `SELECT manifest_no, marine_ref, country_code, contact_email, created_ts, quantity
		FROM qnm.emea_marine_manifest WHERE manifest_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineManifest
	for rows.Next() {
		var r EmeaMarineManifest
		if err := rows.Scan(&r.ManifestNo, &r.MarineRef, &r.CountryCode, &r.ContactEmail, &r.CreatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineManifestByCountryCode returns every emea marine manifest matching the country code.
func (s *Store) FindEmeaMarineManifestByCountryCode(ctx context.Context, countryCode string) ([]EmeaMarineManifest, error) {
	const q = `SELECT manifest_no, marine_ref, country_code, contact_email, created_ts, quantity
		FROM qnm.emea_marine_manifest WHERE country_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineManifestByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineManifest
	for rows.Next() {
		var r EmeaMarineManifest
		if err := rows.Scan(&r.ManifestNo, &r.MarineRef, &r.CountryCode, &r.ContactEmail, &r.CreatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineManifestWithinAppetite4 approves emea marine manifest for the quarter-end accrual.
func IsEmeaMarineManifestWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineManifestByQuantity returns every emea marine manifest matching the quantity.
func (s *Store) FindEmeaMarineManifestByQuantity(ctx context.Context, quantity int) ([]EmeaMarineManifest, error) {
	const q = `SELECT manifest_no, marine_ref, country_code, contact_email, created_ts, quantity
		FROM qnm.emea_marine_manifest WHERE quantity = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineManifestByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineManifest
	for rows.Next() {
		var r EmeaMarineManifest
		if err := rows.Scan(&r.ManifestNo, &r.MarineRef, &r.CountryCode, &r.ContactEmail, &r.CreatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineManifestByQuantity2 returns every emea marine manifest matching the quantity.
func (s *Store) FindEmeaMarineManifestByQuantity2(ctx context.Context, quantity int) ([]EmeaMarineManifest, error) {
	const q = `SELECT manifest_no, marine_ref, country_code, contact_email, created_ts, quantity
		FROM qnm.emea_marine_manifest WHERE quantity = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineManifestByQuantity2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineManifest
	for rows.Next() {
		var r EmeaMarineManifest
		if err := rows.Scan(&r.ManifestNo, &r.MarineRef, &r.CountryCode, &r.ContactEmail, &r.CreatedTs, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineManifestWithinLimit6 reverses emea marine manifest for the nightly close.
func IsEmeaMarineManifestWithinLimit6(amount float64, ceiling float64) bool {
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

