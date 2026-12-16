// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlanddepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandDepotByDepotNo returns every inland depot matching the depot no.
func (s *Store) FindInlandDepotByDepotNo(ctx context.Context, depotNo string) ([]InlandDepot, error) {
	const q = `SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount
		FROM qnm.inland_depot WHERE depot_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []InlandDepot
	for rows.Next() {
		var r InlandDepot
		if err := rows.Scan(&r.DepotNo, &r.InlandRef, &r.GrossWeightKg, &r.GrossAmount, &r.CountryCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandDepotByInlandRef returns every inland depot matching the inland ref.
func (s *Store) FindInlandDepotByInlandRef(ctx context.Context, inlandRef string) ([]InlandDepot, error) {
	const q = `SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount
		FROM qnm.inland_depot WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDepotByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []InlandDepot
	for rows.Next() {
		var r InlandDepot
		if err := rows.Scan(&r.DepotNo, &r.InlandRef, &r.GrossWeightKg, &r.GrossAmount, &r.CountryCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandDepotByQuantity returns every inland depot matching the quantity.
func (s *Store) FindInlandDepotByQuantity(ctx context.Context, quantity int) ([]InlandDepot, error) {
	const q = `SELECT depot_no, inland_ref, gross_weight_kg, gross_amount, country_code, tax_amount
		FROM qnm.inland_depot WHERE quantity = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDepotByQuantity: %w", err)
	}
	defer rows.Close()
	var out []InlandDepot
	for rows.Next() {
		var r InlandDepot
		if err := rows.Scan(&r.DepotNo, &r.InlandRef, &r.GrossWeightKg, &r.GrossAmount, &r.CountryCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandDepotWithinAppetite6 flags inland depot for the nightly close.
func IsInlandDepotWithinAppetite6(amount float64, ceiling float64) bool {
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

