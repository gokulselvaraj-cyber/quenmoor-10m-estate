// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargowarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoWarrantyByWarrantyNo returns every cargo warranty matching the warranty no.
func (s *Store) FindCargoWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]CargoWarranty, error) {
	const q = `SELECT warranty_no, cargo_ref, gross_amount, quantity, line_count, created_ts
		FROM qnm.cargo_warranty WHERE warranty_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []CargoWarranty
	for rows.Next() {
		var r CargoWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.CargoRef, &r.GrossAmount, &r.Quantity, &r.LineCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoWarrantyWithinAuthority3 re-rates cargo warranty before it reaches the ledger.
func IsCargoWarrantyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindCargoWarrantyByLineCount returns every cargo warranty matching the line count.
func (s *Store) FindCargoWarrantyByLineCount(ctx context.Context, lineCount int) ([]CargoWarranty, error) {
	const q = `SELECT warranty_no, cargo_ref, gross_amount, quantity, line_count, created_ts
		FROM qnm.cargo_warranty WHERE line_count = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoWarrantyByLineCount: %w", err)
	}
	defer rows.Close()
	var out []CargoWarranty
	for rows.Next() {
		var r CargoWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.CargoRef, &r.GrossAmount, &r.Quantity, &r.LineCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoWarrantyByLineCount2 returns every cargo warranty matching the line count.
func (s *Store) FindCargoWarrantyByLineCount2(ctx context.Context, lineCount int) ([]CargoWarranty, error) {
	const q = `SELECT warranty_no, cargo_ref, gross_amount, quantity, line_count, created_ts
		FROM qnm.cargo_warranty WHERE line_count = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoWarrantyByLineCount2: %w", err)
	}
	defer rows.Close()
	var out []CargoWarranty
	for rows.Next() {
		var r CargoWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.CargoRef, &r.GrossAmount, &r.Quantity, &r.LineCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

