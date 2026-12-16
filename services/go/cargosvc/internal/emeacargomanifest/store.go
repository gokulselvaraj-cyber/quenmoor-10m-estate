// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargomanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoManifestByManifestNo returns every emea cargo manifest matching the manifest no.
func (s *Store) FindEmeaCargoManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaCargoManifest, error) {
	const q = `SELECT manifest_no, cargo_ref, created_by, country_code, effective_date, cancelled_flag
		FROM qnm.emea_cargo_manifest WHERE manifest_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoManifest
	for rows.Next() {
		var r EmeaCargoManifest
		if err := rows.Scan(&r.ManifestNo, &r.CargoRef, &r.CreatedBy, &r.CountryCode, &r.EffectiveDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoManifestWithinLimit4 posts emea cargo manifest for the nightly close.
func IsEmeaCargoManifestWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaCargoManifestByLineCount returns every emea cargo manifest matching the line count.
func (s *Store) FindEmeaCargoManifestByLineCount(ctx context.Context, lineCount int) ([]EmeaCargoManifest, error) {
	const q = `SELECT manifest_no, cargo_ref, created_by, country_code, effective_date, cancelled_flag
		FROM qnm.emea_cargo_manifest WHERE line_count = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoManifestByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoManifest
	for rows.Next() {
		var r EmeaCargoManifest
		if err := rows.Scan(&r.ManifestNo, &r.CargoRef, &r.CreatedBy, &r.CountryCode, &r.EffectiveDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoManifestByCountryCode returns every emea cargo manifest matching the country code.
func (s *Store) FindEmeaCargoManifestByCountryCode(ctx context.Context, countryCode string) ([]EmeaCargoManifest, error) {
	const q = `SELECT manifest_no, cargo_ref, created_by, country_code, effective_date, cancelled_flag
		FROM qnm.emea_cargo_manifest WHERE country_code = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoManifestByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoManifest
	for rows.Next() {
		var r EmeaCargoManifest
		if err := rows.Scan(&r.ManifestNo, &r.CargoRef, &r.CreatedBy, &r.CountryCode, &r.EffectiveDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

