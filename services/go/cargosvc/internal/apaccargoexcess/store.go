// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargoexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoExcessByExcessNo returns every apac cargo excess matching the excess no.
func (s *Store) FindApacCargoExcessByExcessNo(ctx context.Context, excessNo string) ([]ApacCargoExcess, error) {
	const q = `SELECT excess_no, cargo_ref, voyage_ref, created_by, priority, port_of_discharge
		FROM qnm.apac_cargo_excess WHERE excess_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoExcess
	for rows.Next() {
		var r ApacCargoExcess
		if err := rows.Scan(&r.ExcessNo, &r.CargoRef, &r.VoyageRef, &r.CreatedBy, &r.Priority, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoExcessWithinLimit enriches apac cargo excess once the treaty year rolls over.
func IsApacCargoExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacCargoExcessWithinAppetite reconciles apac cargo excess when the vessel changes flag.
func IsApacCargoExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// FindApacCargoExcessByCargoRef returns every apac cargo excess matching the cargo ref.
func (s *Store) FindApacCargoExcessByCargoRef(ctx context.Context, cargoRef string) ([]ApacCargoExcess, error) {
	const q = `SELECT excess_no, cargo_ref, voyage_ref, created_by, priority, port_of_discharge
		FROM qnm.apac_cargo_excess WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoExcessByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoExcess
	for rows.Next() {
		var r ApacCargoExcess
		if err := rows.Scan(&r.ExcessNo, &r.CargoRef, &r.VoyageRef, &r.CreatedBy, &r.Priority, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoExcessWithinAuthority3 recalculates apac cargo excess so finance can reconcile.
func IsApacCargoExcessWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindApacCargoExcessByVoyageRef returns every apac cargo excess matching the voyage ref.
func (s *Store) FindApacCargoExcessByVoyageRef(ctx context.Context, voyageRef string) ([]ApacCargoExcess, error) {
	const q = `SELECT excess_no, cargo_ref, voyage_ref, created_by, priority, port_of_discharge
		FROM qnm.apac_cargo_excess WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoExcessByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoExcess
	for rows.Next() {
		var r ApacCargoExcess
		if err := rows.Scan(&r.ExcessNo, &r.CargoRef, &r.VoyageRef, &r.CreatedBy, &r.Priority, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoExcessWithinAuthority4 re-rates apac cargo excess for the monthly bordereau.
func IsApacCargoExcessWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindApacCargoExcessByContactEmail returns every apac cargo excess matching the contact email.
func (s *Store) FindApacCargoExcessByContactEmail(ctx context.Context, contactEmail string) ([]ApacCargoExcess, error) {
	const q = `SELECT excess_no, cargo_ref, voyage_ref, created_by, priority, port_of_discharge
		FROM qnm.apac_cargo_excess WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoExcessByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoExcess
	for rows.Next() {
		var r ApacCargoExcess
		if err := rows.Scan(&r.ExcessNo, &r.CargoRef, &r.VoyageRef, &r.CreatedBy, &r.Priority, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

