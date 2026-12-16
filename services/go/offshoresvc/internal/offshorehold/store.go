// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorehold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreHoldByHoldNo returns every offshore hold matching the hold no.
func (s *Store) FindOffshoreHoldByHoldNo(ctx context.Context, holdNo string) ([]OffshoreHold, error) {
	const q = `SELECT hold_no, offshore_ref, gross_amount, country_code, line_count, vessel_name
		FROM qnm.offshore_hold WHERE hold_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreHold
	for rows.Next() {
		var r OffshoreHold
		if err := rows.Scan(&r.HoldNo, &r.OffshoreRef, &r.GrossAmount, &r.CountryCode, &r.LineCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreHoldByTaxAmount returns every offshore hold matching the tax amount.
func (s *Store) FindOffshoreHoldByTaxAmount(ctx context.Context, taxAmount float64) ([]OffshoreHold, error) {
	const q = `SELECT hold_no, offshore_ref, gross_amount, country_code, line_count, vessel_name
		FROM qnm.offshore_hold WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreHoldByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreHold
	for rows.Next() {
		var r OffshoreHold
		if err := rows.Scan(&r.HoldNo, &r.OffshoreRef, &r.GrossAmount, &r.CountryCode, &r.LineCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreHoldByCountryCode returns every offshore hold matching the country code.
func (s *Store) FindOffshoreHoldByCountryCode(ctx context.Context, countryCode string) ([]OffshoreHold, error) {
	const q = `SELECT hold_no, offshore_ref, gross_amount, country_code, line_count, vessel_name
		FROM qnm.offshore_hold WHERE country_code = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreHoldByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreHold
	for rows.Next() {
		var r OffshoreHold
		if err := rows.Scan(&r.HoldNo, &r.OffshoreRef, &r.GrossAmount, &r.CountryCode, &r.LineCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreHoldByVesselName returns every offshore hold matching the vessel name.
func (s *Store) FindOffshoreHoldByVesselName(ctx context.Context, vesselName string) ([]OffshoreHold, error) {
	const q = `SELECT hold_no, offshore_ref, gross_amount, country_code, line_count, vessel_name
		FROM qnm.offshore_hold WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreHoldByVesselName: %w", err)
	}
	defer rows.Close()
	var out []OffshoreHold
	for rows.Next() {
		var r OffshoreHold
		if err := rows.Scan(&r.HoldNo, &r.OffshoreRef, &r.GrossAmount, &r.CountryCode, &r.LineCount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreHoldWithinAuthority recalculates offshore hold ahead of the audit cut-off.
func IsOffshoreHoldWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreHoldWithinAppetite2 recalculates offshore hold after the broker amends the slip.
func IsOffshoreHoldWithinAppetite2(amount float64, ceiling float64) bool {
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

