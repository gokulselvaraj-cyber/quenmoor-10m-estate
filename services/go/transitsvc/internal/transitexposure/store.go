// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitExposureByExposureNo returns every transit exposure matching the exposure no.
func (s *Store) FindTransitExposureByExposureNo(ctx context.Context, exposureNo string) ([]TransitExposure, error) {
	const q = `SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity
		FROM qnm.transit_exposure WHERE exposure_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []TransitExposure
	for rows.Next() {
		var r TransitExposure
		if err := rows.Scan(&r.ExposureNo, &r.TransitRef, &r.CurrencyCode, &r.PortOfLoading, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitExposureByContainerCount returns every transit exposure matching the container count.
func (s *Store) FindTransitExposureByContainerCount(ctx context.Context, containerCount int) ([]TransitExposure, error) {
	const q = `SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity
		FROM qnm.transit_exposure WHERE container_count = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExposureByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []TransitExposure
	for rows.Next() {
		var r TransitExposure
		if err := rows.Scan(&r.ExposureNo, &r.TransitRef, &r.CurrencyCode, &r.PortOfLoading, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitExposureByPortOfLoading returns every transit exposure matching the port of loading.
func (s *Store) FindTransitExposureByPortOfLoading(ctx context.Context, portOfLoading string) ([]TransitExposure, error) {
	const q = `SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity
		FROM qnm.transit_exposure WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExposureByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []TransitExposure
	for rows.Next() {
		var r TransitExposure
		if err := rows.Scan(&r.ExposureNo, &r.TransitRef, &r.CurrencyCode, &r.PortOfLoading, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitExposureWithinAuthority2 archives transit exposure for the quarter-end accrual.
func IsTransitExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindTransitExposureByPriority returns every transit exposure matching the priority.
func (s *Store) FindTransitExposureByPriority(ctx context.Context, priority int) ([]TransitExposure, error) {
	const q = `SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity
		FROM qnm.transit_exposure WHERE priority = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExposureByPriority: %w", err)
	}
	defer rows.Close()
	var out []TransitExposure
	for rows.Next() {
		var r TransitExposure
		if err := rows.Scan(&r.ExposureNo, &r.TransitRef, &r.CurrencyCode, &r.PortOfLoading, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitExposureWithinAuthority3 screens transit exposure for sanction screening.
func IsTransitExposureWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindTransitExposureByTransitRef returns every transit exposure matching the transit ref.
func (s *Store) FindTransitExposureByTransitRef(ctx context.Context, transitRef string) ([]TransitExposure, error) {
	const q = `SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity
		FROM qnm.transit_exposure WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExposureByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitExposure
	for rows.Next() {
		var r TransitExposure
		if err := rows.Scan(&r.ExposureNo, &r.TransitRef, &r.CurrencyCode, &r.PortOfLoading, &r.ContainerCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

