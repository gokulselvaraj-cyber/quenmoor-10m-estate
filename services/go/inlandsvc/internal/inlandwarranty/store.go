// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandWarrantyByWarrantyNo returns every inland warranty matching the warranty no.
func (s *Store) FindInlandWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]InlandWarranty, error) {
	const q = `SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount
		FROM qnm.inland_warranty WHERE warranty_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []InlandWarranty
	for rows.Next() {
		var r InlandWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.InlandRef, &r.GrossWeightKg, &r.PerilCode, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandWarrantyByWarrantyNo2 returns every inland warranty matching the warranty no.
func (s *Store) FindInlandWarrantyByWarrantyNo2(ctx context.Context, warrantyNo string) ([]InlandWarranty, error) {
	const q = `SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount
		FROM qnm.inland_warranty WHERE warranty_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandWarrantyByWarrantyNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandWarranty
	for rows.Next() {
		var r InlandWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.InlandRef, &r.GrossWeightKg, &r.PerilCode, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandWarrantyByVoyageRef returns every inland warranty matching the voyage ref.
func (s *Store) FindInlandWarrantyByVoyageRef(ctx context.Context, voyageRef string) ([]InlandWarranty, error) {
	const q = `SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount
		FROM qnm.inland_warranty WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandWarrantyByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []InlandWarranty
	for rows.Next() {
		var r InlandWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.InlandRef, &r.GrossWeightKg, &r.PerilCode, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandWarrantyWithinTolerance4 allocates inland warranty for sanction screening.
func IsInlandWarrantyWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

