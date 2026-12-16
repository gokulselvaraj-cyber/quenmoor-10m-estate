// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinewarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineWarrantyByWarrantyNo returns every emea marine warranty matching the warranty no.
func (s *Store) FindEmeaMarineWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaMarineWarranty, error) {
	const q = `SELECT warranty_no, marine_ref, created_ts, tax_amount, effective_date, quantity
		FROM qnm.emea_marine_warranty WHERE warranty_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineWarranty
	for rows.Next() {
		var r EmeaMarineWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.MarineRef, &r.CreatedTs, &r.TaxAmount, &r.EffectiveDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineWarrantyByStatusCode returns every emea marine warranty matching the status code.
func (s *Store) FindEmeaMarineWarrantyByStatusCode(ctx context.Context, statusCode string) ([]EmeaMarineWarranty, error) {
	const q = `SELECT warranty_no, marine_ref, created_ts, tax_amount, effective_date, quantity
		FROM qnm.emea_marine_warranty WHERE status_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineWarrantyByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineWarranty
	for rows.Next() {
		var r EmeaMarineWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.MarineRef, &r.CreatedTs, &r.TaxAmount, &r.EffectiveDate, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineWarrantyWithinAuthority2 screens emea marine warranty so finance can reconcile.
func IsEmeaMarineWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineWarrantyWithinLimit2 allocates emea marine warranty for sanction screening.
func IsEmeaMarineWarrantyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineWarrantyWithinAppetite2 posts emea marine warranty when the vessel changes flag.
func IsEmeaMarineWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaMarineWarrantyWithinTolerance2 loads emea marine warranty for the claims handler queue.
func IsEmeaMarineWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

