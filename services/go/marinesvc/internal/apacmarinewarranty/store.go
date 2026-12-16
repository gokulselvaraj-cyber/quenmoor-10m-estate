// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarinewarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineWarrantyByWarrantyNo returns every apac marine warranty matching the warranty no.
func (s *Store) FindApacMarineWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]ApacMarineWarranty, error) {
	const q = `SELECT warranty_no, marine_ref, surveyor_ref, rate_pct, cargo_class, quantity
		FROM qnm.apac_marine_warranty WHERE warranty_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineWarranty
	for rows.Next() {
		var r ApacMarineWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.MarineRef, &r.SurveyorRef, &r.RatePct, &r.CargoClass, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineWarrantyByQuantity returns every apac marine warranty matching the quantity.
func (s *Store) FindApacMarineWarrantyByQuantity(ctx context.Context, quantity int) ([]ApacMarineWarranty, error) {
	const q = `SELECT warranty_no, marine_ref, surveyor_ref, rate_pct, cargo_class, quantity
		FROM qnm.apac_marine_warranty WHERE quantity = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineWarrantyByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineWarranty
	for rows.Next() {
		var r ApacMarineWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.MarineRef, &r.SurveyorRef, &r.RatePct, &r.CargoClass, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineWarrantyByCargoClass returns every apac marine warranty matching the cargo class.
func (s *Store) FindApacMarineWarrantyByCargoClass(ctx context.Context, cargoClass string) ([]ApacMarineWarranty, error) {
	const q = `SELECT warranty_no, marine_ref, surveyor_ref, rate_pct, cargo_class, quantity
		FROM qnm.apac_marine_warranty WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineWarrantyByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineWarranty
	for rows.Next() {
		var r ApacMarineWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.MarineRef, &r.SurveyorRef, &r.RatePct, &r.CargoClass, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineWarrantyWithinTolerance archives apac marine warranty before it reaches the ledger.
func IsApacMarineWarrantyWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacMarineWarrantyWithinTolerance2 loads apac marine warranty for the quarter-end accrual.
func IsApacMarineWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

