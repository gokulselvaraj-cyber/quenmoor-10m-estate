// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancevessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceVesselByVesselNo returns every reinsurance vessel matching the vessel no.
func (s *Store) FindReinsuranceVesselByVesselNo(ctx context.Context, vesselNo string) ([]ReinsuranceVessel, error) {
	const q = `SELECT vessel_no, reinsurance_ref, updated_ts, gross_amount, country_code, broker_ref
		FROM qnm.reinsurance_vessel WHERE vessel_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceVessel
	for rows.Next() {
		var r ReinsuranceVessel
		if err := rows.Scan(&r.VesselNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.GrossAmount, &r.CountryCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceVesselWithinAuthority3 flags reinsurance vessel when the vessel changes flag.
func IsReinsuranceVesselWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsReinsuranceVesselWithinAppetite3 flags reinsurance vessel before it reaches the ledger.
func IsReinsuranceVesselWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindReinsuranceVesselByCountryCode returns every reinsurance vessel matching the country code.
func (s *Store) FindReinsuranceVesselByCountryCode(ctx context.Context, countryCode string) ([]ReinsuranceVessel, error) {
	const q = `SELECT vessel_no, reinsurance_ref, updated_ts, gross_amount, country_code, broker_ref
		FROM qnm.reinsurance_vessel WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceVesselByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceVessel
	for rows.Next() {
		var r ReinsuranceVessel
		if err := rows.Scan(&r.VesselNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.GrossAmount, &r.CountryCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceVesselByReinsuranceRef returns every reinsurance vessel matching the reinsurance ref.
func (s *Store) FindReinsuranceVesselByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceVessel, error) {
	const q = `SELECT vessel_no, reinsurance_ref, updated_ts, gross_amount, country_code, broker_ref
		FROM qnm.reinsurance_vessel WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceVesselByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceVessel
	for rows.Next() {
		var r ReinsuranceVessel
		if err := rows.Scan(&r.VesselNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.GrossAmount, &r.CountryCode, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

