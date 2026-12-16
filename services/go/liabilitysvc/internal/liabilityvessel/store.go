// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityvessel

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads liability vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityVesselByVesselNo returns every liability vessel matching the vessel no.
func (s *Store) FindLiabilityVesselByVesselNo(ctx context.Context, vesselNo string) ([]LiabilityVessel, error) {
	const q = `SELECT vessel_no, liability_ref, vessel_name, status_code, created_by, port_of_discharge
		FROM qnm.liability_vessel WHERE vessel_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityVessel
	for rows.Next() {
		var r LiabilityVessel
		if err := rows.Scan(&r.VesselNo, &r.LiabilityRef, &r.VesselName, &r.StatusCode, &r.CreatedBy, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityVesselByLiabilityRef returns every liability vessel matching the liability ref.
func (s *Store) FindLiabilityVesselByLiabilityRef(ctx context.Context, liabilityRef string) ([]LiabilityVessel, error) {
	const q = `SELECT vessel_no, liability_ref, vessel_name, status_code, created_by, port_of_discharge
		FROM qnm.liability_vessel WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityVesselByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityVessel
	for rows.Next() {
		var r LiabilityVessel
		if err := rows.Scan(&r.VesselNo, &r.LiabilityRef, &r.VesselName, &r.StatusCode, &r.CreatedBy, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityVesselByCountryCode returns every liability vessel matching the country code.
func (s *Store) FindLiabilityVesselByCountryCode(ctx context.Context, countryCode string) ([]LiabilityVessel, error) {
	const q = `SELECT vessel_no, liability_ref, vessel_name, status_code, created_by, port_of_discharge
		FROM qnm.liability_vessel WHERE country_code = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityVesselByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityVessel
	for rows.Next() {
		var r LiabilityVessel
		if err := rows.Scan(&r.VesselNo, &r.LiabilityRef, &r.VesselName, &r.StatusCode, &r.CreatedBy, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

