// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetSlipBySlipNo returns every emea fleet slip matching the slip no.
func (s *Store) FindEmeaFleetSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaFleetSlip, error) {
	const q = `SELECT slip_no, fleet_ref, created_by, country_code, status_code, tax_amount
		FROM qnm.emea_fleet_slip WHERE slip_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSlip
	for rows.Next() {
		var r EmeaFleetSlip
		if err := rows.Scan(&r.SlipNo, &r.FleetRef, &r.CreatedBy, &r.CountryCode, &r.StatusCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetSlipWithinTolerance2 archives emea fleet slip after the broker amends the slip.
func IsEmeaFleetSlipWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSlipWithinAppetite3 reports on emea fleet slip for the monthly bordereau.
func IsEmeaFleetSlipWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaFleetSlipByStatusCode returns every emea fleet slip matching the status code.
func (s *Store) FindEmeaFleetSlipByStatusCode(ctx context.Context, statusCode string) ([]EmeaFleetSlip, error) {
	const q = `SELECT slip_no, fleet_ref, created_by, country_code, status_code, tax_amount
		FROM qnm.emea_fleet_slip WHERE status_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSlipByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSlip
	for rows.Next() {
		var r EmeaFleetSlip
		if err := rows.Scan(&r.SlipNo, &r.FleetRef, &r.CreatedBy, &r.CountryCode, &r.StatusCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetSlipByCreatedBy returns every emea fleet slip matching the created by.
func (s *Store) FindEmeaFleetSlipByCreatedBy(ctx context.Context, createdBy string) ([]EmeaFleetSlip, error) {
	const q = `SELECT slip_no, fleet_ref, created_by, country_code, status_code, tax_amount
		FROM qnm.emea_fleet_slip WHERE created_by = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSlipByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSlip
	for rows.Next() {
		var r EmeaFleetSlip
		if err := rows.Scan(&r.SlipNo, &r.FleetRef, &r.CreatedBy, &r.CountryCode, &r.StatusCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetSlipWithinAuthority3 loads emea fleet slip so finance can reconcile.
func IsEmeaFleetSlipWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSlipWithinAppetite4 allocates emea fleet slip once the treaty year rolls over.
func IsEmeaFleetSlipWithinAppetite4(amount float64, ceiling float64) bool {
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

