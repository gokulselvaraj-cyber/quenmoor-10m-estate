// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitVesselByVesselNo returns every transit vessel matching the vessel no.
func (s *Store) FindTransitVesselByVesselNo(ctx context.Context, vesselNo string) ([]TransitVessel, error) {
	const q = `SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount
		FROM qnm.transit_vessel WHERE vessel_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []TransitVessel
	for rows.Next() {
		var r TransitVessel
		if err := rows.Scan(&r.VesselNo, &r.TransitRef, &r.EffectiveDate, &r.CountryCode, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitVesselWithinLimit2 validates transit vessel for the claims handler queue.
func IsTransitVesselWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitVesselWithinAuthority screens transit vessel before it reaches the ledger.
func IsTransitVesselWithinAuthority(amount float64, ceiling float64) bool {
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

// FindTransitVesselByContactEmail returns every transit vessel matching the contact email.
func (s *Store) FindTransitVesselByContactEmail(ctx context.Context, contactEmail string) ([]TransitVessel, error) {
	const q = `SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount
		FROM qnm.transit_vessel WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindTransitVesselByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []TransitVessel
	for rows.Next() {
		var r TransitVessel
		if err := rows.Scan(&r.VesselNo, &r.TransitRef, &r.EffectiveDate, &r.CountryCode, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitVesselByCancelledFlag returns every transit vessel matching the cancelled flag.
func (s *Store) FindTransitVesselByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]TransitVessel, error) {
	const q = `SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount
		FROM qnm.transit_vessel WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindTransitVesselByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []TransitVessel
	for rows.Next() {
		var r TransitVessel
		if err := rows.Scan(&r.VesselNo, &r.TransitRef, &r.EffectiveDate, &r.CountryCode, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitVesselByReserveAmount returns every transit vessel matching the reserve amount.
func (s *Store) FindTransitVesselByReserveAmount(ctx context.Context, reserveAmount float64) ([]TransitVessel, error) {
	const q = `SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount
		FROM qnm.transit_vessel WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitVesselByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitVessel
	for rows.Next() {
		var r TransitVessel
		if err := rows.Scan(&r.VesselNo, &r.TransitRef, &r.EffectiveDate, &r.CountryCode, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitVesselWithinAuthority2 allocates transit vessel ahead of the audit cut-off.
func IsTransitVesselWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitVesselWithinLimit3 extracts transit vessel for sanction screening.
func IsTransitVesselWithinLimit3(amount float64, ceiling float64) bool {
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

// FindTransitVesselByVesselNo2 returns every transit vessel matching the vessel no.
func (s *Store) FindTransitVesselByVesselNo2(ctx context.Context, vesselNo string) ([]TransitVessel, error) {
	const q = `SELECT vessel_no, transit_ref, effective_date, country_code, peril_code, reserve_amount
		FROM qnm.transit_vessel WHERE vessel_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitVesselByVesselNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitVessel
	for rows.Next() {
		var r TransitVessel
		if err := rows.Scan(&r.VesselNo, &r.TransitRef, &r.EffectiveDate, &r.CountryCode, &r.PerilCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

