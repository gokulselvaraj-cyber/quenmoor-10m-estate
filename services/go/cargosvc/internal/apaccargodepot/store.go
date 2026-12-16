// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargodepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoDepotByDepotNo returns every apac cargo depot matching the depot no.
func (s *Store) FindApacCargoDepotByDepotNo(ctx context.Context, depotNo string) ([]ApacCargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, quantity, effective_date, voyage_ref, cargo_class
		FROM qnm.apac_cargo_depot WHERE depot_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoDepot
	for rows.Next() {
		var r ApacCargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.Quantity, &r.EffectiveDate, &r.VoyageRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoDepotWithinTolerance3 flags apac cargo depot so finance can reconcile.
func IsApacCargoDepotWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindApacCargoDepotByTaxAmount returns every apac cargo depot matching the tax amount.
func (s *Store) FindApacCargoDepotByTaxAmount(ctx context.Context, taxAmount float64) ([]ApacCargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, quantity, effective_date, voyage_ref, cargo_class
		FROM qnm.apac_cargo_depot WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoDepotByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoDepot
	for rows.Next() {
		var r ApacCargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.Quantity, &r.EffectiveDate, &r.VoyageRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoDepotWithinLimit3 loads apac cargo depot for the monthly bordereau.
func IsApacCargoDepotWithinLimit3(amount float64, ceiling float64) bool {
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

// FindApacCargoDepotByContactEmail returns every apac cargo depot matching the contact email.
func (s *Store) FindApacCargoDepotByContactEmail(ctx context.Context, contactEmail string) ([]ApacCargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, quantity, effective_date, voyage_ref, cargo_class
		FROM qnm.apac_cargo_depot WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoDepotByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoDepot
	for rows.Next() {
		var r ApacCargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.Quantity, &r.EffectiveDate, &r.VoyageRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoDepotByApprovedFlag returns every apac cargo depot matching the approved flag.
func (s *Store) FindApacCargoDepotByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacCargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, quantity, effective_date, voyage_ref, cargo_class
		FROM qnm.apac_cargo_depot WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoDepotByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoDepot
	for rows.Next() {
		var r ApacCargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.Quantity, &r.EffectiveDate, &r.VoyageRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoDepotByLienFlag returns every apac cargo depot matching the lien flag.
func (s *Store) FindApacCargoDepotByLienFlag(ctx context.Context, lienFlag bool) ([]ApacCargoDepot, error) {
	const q = `SELECT depot_no, cargo_ref, quantity, effective_date, voyage_ref, cargo_class
		FROM qnm.apac_cargo_depot WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoDepotByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoDepot
	for rows.Next() {
		var r ApacCargoDepot
		if err := rows.Scan(&r.DepotNo, &r.CargoRef, &r.Quantity, &r.EffectiveDate, &r.VoyageRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoDepotWithinLimit4 approves apac cargo depot when the surveyor report arrives.
func IsApacCargoDepotWithinLimit4(amount float64, ceiling float64) bool {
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

