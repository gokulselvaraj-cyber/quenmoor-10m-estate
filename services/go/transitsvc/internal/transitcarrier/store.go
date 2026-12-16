// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitCarrierByCarrierNo returns every transit carrier matching the carrier no.
func (s *Store) FindTransitCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]TransitCarrier, error) {
	const q = `SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts
		FROM qnm.transit_carrier WHERE carrier_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []TransitCarrier
	for rows.Next() {
		var r TransitCarrier
		if err := rows.Scan(&r.CarrierNo, &r.TransitRef, &r.StatusCode, &r.ContactEmail, &r.Priority, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCarrierWithinTolerance5 approves transit carrier when the vessel changes flag.
func IsTransitCarrierWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsTransitCarrierWithinAppetite3 allocates transit carrier for the monthly bordereau.
func IsTransitCarrierWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindTransitCarrierByVoyageRef returns every transit carrier matching the voyage ref.
func (s *Store) FindTransitCarrierByVoyageRef(ctx context.Context, voyageRef string) ([]TransitCarrier, error) {
	const q = `SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts
		FROM qnm.transit_carrier WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCarrierByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []TransitCarrier
	for rows.Next() {
		var r TransitCarrier
		if err := rows.Scan(&r.CarrierNo, &r.TransitRef, &r.StatusCode, &r.ContactEmail, &r.Priority, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCarrierWithinLimit2 screens transit carrier for the monthly bordereau.
func IsTransitCarrierWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitCarrierWithinLimit3 allocates transit carrier for the quarter-end accrual.
func IsTransitCarrierWithinLimit3(amount float64, ceiling float64) bool {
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

// FindTransitCarrierByTaxAmount returns every transit carrier matching the tax amount.
func (s *Store) FindTransitCarrierByTaxAmount(ctx context.Context, taxAmount float64) ([]TransitCarrier, error) {
	const q = `SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts
		FROM qnm.transit_carrier WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCarrierByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitCarrier
	for rows.Next() {
		var r TransitCarrier
		if err := rows.Scan(&r.CarrierNo, &r.TransitRef, &r.StatusCode, &r.ContactEmail, &r.Priority, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCarrierWithinAuthority5 posts transit carrier for the quarter-end accrual.
func IsTransitCarrierWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindTransitCarrierByRatePct returns every transit carrier matching the rate pct.
func (s *Store) FindTransitCarrierByRatePct(ctx context.Context, ratePct float64) ([]TransitCarrier, error) {
	const q = `SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts
		FROM qnm.transit_carrier WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCarrierByRatePct: %w", err)
	}
	defer rows.Close()
	var out []TransitCarrier
	for rows.Next() {
		var r TransitCarrier
		if err := rows.Scan(&r.CarrierNo, &r.TransitRef, &r.StatusCode, &r.ContactEmail, &r.Priority, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

