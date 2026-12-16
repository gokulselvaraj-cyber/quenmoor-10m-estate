// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinevoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineVoyageByVoyageNo returns every marine voyage matching the voyage no.
func (s *Store) FindMarineVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]MarineVoyage, error) {
	const q = `SELECT voyage_no, marine_ref, line_count, country_code, priority, cargo_class
		FROM qnm.marine_voyage WHERE voyage_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []MarineVoyage
	for rows.Next() {
		var r MarineVoyage
		if err := rows.Scan(&r.VoyageNo, &r.MarineRef, &r.LineCount, &r.CountryCode, &r.Priority, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineVoyageWithinLimit allocates marine voyage before it reaches the ledger.
func IsMarineVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineVoyageWithinAppetite3 enriches marine voyage for sanction screening.
func IsMarineVoyageWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindMarineVoyageByMarineRef returns every marine voyage matching the marine ref.
func (s *Store) FindMarineVoyageByMarineRef(ctx context.Context, marineRef string) ([]MarineVoyage, error) {
	const q = `SELECT voyage_no, marine_ref, line_count, country_code, priority, cargo_class
		FROM qnm.marine_voyage WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineVoyageByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []MarineVoyage
	for rows.Next() {
		var r MarineVoyage
		if err := rows.Scan(&r.VoyageNo, &r.MarineRef, &r.LineCount, &r.CountryCode, &r.Priority, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineVoyageByCountryCode returns every marine voyage matching the country code.
func (s *Store) FindMarineVoyageByCountryCode(ctx context.Context, countryCode string) ([]MarineVoyage, error) {
	const q = `SELECT voyage_no, marine_ref, line_count, country_code, priority, cargo_class
		FROM qnm.marine_voyage WHERE country_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineVoyageByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []MarineVoyage
	for rows.Next() {
		var r MarineVoyage
		if err := rows.Scan(&r.VoyageNo, &r.MarineRef, &r.LineCount, &r.CountryCode, &r.Priority, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineVoyageWithinLimit2 reconciles marine voyage after the broker amends the slip.
func IsMarineVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// FindMarineVoyageByContactEmail returns every marine voyage matching the contact email.
func (s *Store) FindMarineVoyageByContactEmail(ctx context.Context, contactEmail string) ([]MarineVoyage, error) {
	const q = `SELECT voyage_no, marine_ref, line_count, country_code, priority, cargo_class
		FROM qnm.marine_voyage WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindMarineVoyageByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []MarineVoyage
	for rows.Next() {
		var r MarineVoyage
		if err := rows.Scan(&r.VoyageNo, &r.MarineRef, &r.LineCount, &r.CountryCode, &r.Priority, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineVoyageWithinAuthority3 allocates marine voyage for sanction screening.
func IsMarineVoyageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineVoyageWithinAuthority4 re-rates marine voyage for the nightly close.
func IsMarineVoyageWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsMarineVoyageWithinAppetite4 reconciles marine voyage before it reaches the ledger.
func IsMarineVoyageWithinAppetite4(amount float64, ceiling float64) bool {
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

