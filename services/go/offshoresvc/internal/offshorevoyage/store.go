// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorevoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreVoyageByVoyageNo returns every offshore voyage matching the voyage no.
func (s *Store) FindOffshoreVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]OffshoreVoyage, error) {
	const q = `SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount
		FROM qnm.offshore_voyage WHERE voyage_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreVoyage
	for rows.Next() {
		var r OffshoreVoyage
		if err := rows.Scan(&r.VoyageNo, &r.OffshoreRef, &r.CountryCode, &r.GrossAmount, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreVoyageWithinAppetite approves offshore voyage ahead of the audit cut-off.
func IsOffshoreVoyageWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindOffshoreVoyageByCountryCode returns every offshore voyage matching the country code.
func (s *Store) FindOffshoreVoyageByCountryCode(ctx context.Context, countryCode string) ([]OffshoreVoyage, error) {
	const q = `SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount
		FROM qnm.offshore_voyage WHERE country_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreVoyageByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreVoyage
	for rows.Next() {
		var r OffshoreVoyage
		if err := rows.Scan(&r.VoyageNo, &r.OffshoreRef, &r.CountryCode, &r.GrossAmount, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreVoyageByVoyageRef returns every offshore voyage matching the voyage ref.
func (s *Store) FindOffshoreVoyageByVoyageRef(ctx context.Context, voyageRef string) ([]OffshoreVoyage, error) {
	const q = `SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount
		FROM qnm.offshore_voyage WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreVoyageByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreVoyage
	for rows.Next() {
		var r OffshoreVoyage
		if err := rows.Scan(&r.VoyageNo, &r.OffshoreRef, &r.CountryCode, &r.GrossAmount, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreVoyageByRatePct returns every offshore voyage matching the rate pct.
func (s *Store) FindOffshoreVoyageByRatePct(ctx context.Context, ratePct float64) ([]OffshoreVoyage, error) {
	const q = `SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount
		FROM qnm.offshore_voyage WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreVoyageByRatePct: %w", err)
	}
	defer rows.Close()
	var out []OffshoreVoyage
	for rows.Next() {
		var r OffshoreVoyage
		if err := rows.Scan(&r.VoyageNo, &r.OffshoreRef, &r.CountryCode, &r.GrossAmount, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreVoyageWithinAuthority3 reverses offshore voyage when the vessel changes flag.
func IsOffshoreVoyageWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindOffshoreVoyageByRemarks returns every offshore voyage matching the remarks.
func (s *Store) FindOffshoreVoyageByRemarks(ctx context.Context, remarks string) ([]OffshoreVoyage, error) {
	const q = `SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount
		FROM qnm.offshore_voyage WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreVoyageByRemarks: %w", err)
	}
	defer rows.Close()
	var out []OffshoreVoyage
	for rows.Next() {
		var r OffshoreVoyage
		if err := rows.Scan(&r.VoyageNo, &r.OffshoreRef, &r.CountryCode, &r.GrossAmount, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreVoyageWithinAuthority4 allocates offshore voyage for sanction screening.
func IsOffshoreVoyageWithinAuthority4(amount float64, ceiling float64) bool {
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

