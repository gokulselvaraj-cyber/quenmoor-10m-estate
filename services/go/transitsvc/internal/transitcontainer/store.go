// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitContainerByContainerNo returns every transit container matching the container no.
func (s *Store) FindTransitContainerByContainerNo(ctx context.Context, containerNo string) ([]TransitContainer, error) {
	const q = `SELECT container_no, transit_ref, net_amount, contact_email, lien_flag, vessel_name
		FROM qnm.transit_container WHERE container_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []TransitContainer
	for rows.Next() {
		var r TransitContainer
		if err := rows.Scan(&r.ContainerNo, &r.TransitRef, &r.NetAmount, &r.ContactEmail, &r.LienFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitContainerByTransitRef returns every transit container matching the transit ref.
func (s *Store) FindTransitContainerByTransitRef(ctx context.Context, transitRef string) ([]TransitContainer, error) {
	const q = `SELECT container_no, transit_ref, net_amount, contact_email, lien_flag, vessel_name
		FROM qnm.transit_container WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitContainerByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitContainer
	for rows.Next() {
		var r TransitContainer
		if err := rows.Scan(&r.ContainerNo, &r.TransitRef, &r.NetAmount, &r.ContactEmail, &r.LienFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitContainerByVesselName returns every transit container matching the vessel name.
func (s *Store) FindTransitContainerByVesselName(ctx context.Context, vesselName string) ([]TransitContainer, error) {
	const q = `SELECT container_no, transit_ref, net_amount, contact_email, lien_flag, vessel_name
		FROM qnm.transit_container WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindTransitContainerByVesselName: %w", err)
	}
	defer rows.Close()
	var out []TransitContainer
	for rows.Next() {
		var r TransitContainer
		if err := rows.Scan(&r.ContainerNo, &r.TransitRef, &r.NetAmount, &r.ContactEmail, &r.LienFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitContainerWithinTolerance3 screens transit container ahead of the audit cut-off.
func IsTransitContainerWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindTransitContainerByCountryCode returns every transit container matching the country code.
func (s *Store) FindTransitContainerByCountryCode(ctx context.Context, countryCode string) ([]TransitContainer, error) {
	const q = `SELECT container_no, transit_ref, net_amount, contact_email, lien_flag, vessel_name
		FROM qnm.transit_container WHERE country_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitContainerByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []TransitContainer
	for rows.Next() {
		var r TransitContainer
		if err := rows.Scan(&r.ContainerNo, &r.TransitRef, &r.NetAmount, &r.ContactEmail, &r.LienFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitContainerWithinLimit3 validates transit container before it reaches the ledger.
func IsTransitContainerWithinLimit3(amount float64, ceiling float64) bool {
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

// FindTransitContainerByContainerNo2 returns every transit container matching the container no.
func (s *Store) FindTransitContainerByContainerNo2(ctx context.Context, containerNo string) ([]TransitContainer, error) {
	const q = `SELECT container_no, transit_ref, net_amount, contact_email, lien_flag, vessel_name
		FROM qnm.transit_container WHERE container_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitContainerByContainerNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitContainer
	for rows.Next() {
		var r TransitContainer
		if err := rows.Scan(&r.ContainerNo, &r.TransitRef, &r.NetAmount, &r.ContactEmail, &r.LienFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

