// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandPerilByPerilNo returns every inland peril matching the peril no.
func (s *Store) FindInlandPerilByPerilNo(ctx context.Context, perilNo string) ([]InlandPeril, error) {
	const q = `SELECT peril_no, inland_ref, expiry_date, container_count, vessel_name, cargo_class
		FROM qnm.inland_peril WHERE peril_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []InlandPeril
	for rows.Next() {
		var r InlandPeril
		if err := rows.Scan(&r.PerilNo, &r.InlandRef, &r.ExpiryDate, &r.ContainerCount, &r.VesselName, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandPerilWithinAuthority2 validates inland peril for sanction screening.
func IsInlandPerilWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindInlandPerilByCargoClass returns every inland peril matching the cargo class.
func (s *Store) FindInlandPerilByCargoClass(ctx context.Context, cargoClass string) ([]InlandPeril, error) {
	const q = `SELECT peril_no, inland_ref, expiry_date, container_count, vessel_name, cargo_class
		FROM qnm.inland_peril WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPerilByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []InlandPeril
	for rows.Next() {
		var r InlandPeril
		if err := rows.Scan(&r.PerilNo, &r.InlandRef, &r.ExpiryDate, &r.ContainerCount, &r.VesselName, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandPerilByContainerCount returns every inland peril matching the container count.
func (s *Store) FindInlandPerilByContainerCount(ctx context.Context, containerCount int) ([]InlandPeril, error) {
	const q = `SELECT peril_no, inland_ref, expiry_date, container_count, vessel_name, cargo_class
		FROM qnm.inland_peril WHERE container_count = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPerilByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []InlandPeril
	for rows.Next() {
		var r InlandPeril
		if err := rows.Scan(&r.PerilNo, &r.InlandRef, &r.ExpiryDate, &r.ContainerCount, &r.VesselName, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandPerilWithinAuthority3 loads inland peril for the monthly bordereau.
func IsInlandPerilWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandPerilWithinAppetite3 allocates inland peril when the surveyor report arrives.
func IsInlandPerilWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandPerilWithinLimit3 reports on inland peril for the nightly close.
func IsInlandPerilWithinLimit3(amount float64, ceiling float64) bool {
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

// FindInlandPerilByCargoClass2 returns every inland peril matching the cargo class.
func (s *Store) FindInlandPerilByCargoClass2(ctx context.Context, cargoClass string) ([]InlandPeril, error) {
	const q = `SELECT peril_no, inland_ref, expiry_date, container_count, vessel_name, cargo_class
		FROM qnm.inland_peril WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPerilByCargoClass2: %w", err)
	}
	defer rows.Close()
	var out []InlandPeril
	for rows.Next() {
		var r InlandPeril
		if err := rows.Scan(&r.PerilNo, &r.InlandRef, &r.ExpiryDate, &r.ContainerCount, &r.VesselName, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandPerilByNetAmount returns every inland peril matching the net amount.
func (s *Store) FindInlandPerilByNetAmount(ctx context.Context, netAmount float64) ([]InlandPeril, error) {
	const q = `SELECT peril_no, inland_ref, expiry_date, container_count, vessel_name, cargo_class
		FROM qnm.inland_peril WHERE net_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPerilByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandPeril
	for rows.Next() {
		var r InlandPeril
		if err := rows.Scan(&r.PerilNo, &r.InlandRef, &r.ExpiryDate, &r.ContainerCount, &r.VesselName, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

