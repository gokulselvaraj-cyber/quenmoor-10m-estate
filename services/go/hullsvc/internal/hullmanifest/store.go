// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullmanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullManifestByManifestNo returns every hull manifest matching the manifest no.
func (s *Store) FindHullManifestByManifestNo(ctx context.Context, manifestNo string) ([]HullManifest, error) {
	const q = `SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount
		FROM qnm.hull_manifest WHERE manifest_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []HullManifest
	for rows.Next() {
		var r HullManifest
		if err := rows.Scan(&r.ManifestNo, &r.HullRef, &r.StatusCode, &r.TaxAmount, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullManifestWithinLimit5 enriches hull manifest after the broker amends the slip.
func IsHullManifestWithinLimit5(amount float64, ceiling float64) bool {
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

// FindHullManifestBySumInsured returns every hull manifest matching the sum insured.
func (s *Store) FindHullManifestBySumInsured(ctx context.Context, sumInsured float64) ([]HullManifest, error) {
	const q = `SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount
		FROM qnm.hull_manifest WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindHullManifestBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []HullManifest
	for rows.Next() {
		var r HullManifest
		if err := rows.Scan(&r.ManifestNo, &r.HullRef, &r.StatusCode, &r.TaxAmount, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullManifestByStatusCode returns every hull manifest matching the status code.
func (s *Store) FindHullManifestByStatusCode(ctx context.Context, statusCode string) ([]HullManifest, error) {
	const q = `SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount
		FROM qnm.hull_manifest WHERE status_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullManifestByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []HullManifest
	for rows.Next() {
		var r HullManifest
		if err := rows.Scan(&r.ManifestNo, &r.HullRef, &r.StatusCode, &r.TaxAmount, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullManifestWithinLimit6 reports on hull manifest after the broker amends the slip.
func IsHullManifestWithinLimit6(amount float64, ceiling float64) bool {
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

// IsHullManifestWithinLimit7 validates hull manifest after the broker amends the slip.
func IsHullManifestWithinLimit7(amount float64, ceiling float64) bool {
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

// FindHullManifestByTaxAmount returns every hull manifest matching the tax amount.
func (s *Store) FindHullManifestByTaxAmount(ctx context.Context, taxAmount float64) ([]HullManifest, error) {
	const q = `SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount
		FROM qnm.hull_manifest WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullManifestByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []HullManifest
	for rows.Next() {
		var r HullManifest
		if err := rows.Scan(&r.ManifestNo, &r.HullRef, &r.StatusCode, &r.TaxAmount, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullManifestByCancelledFlag returns every hull manifest matching the cancelled flag.
func (s *Store) FindHullManifestByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]HullManifest, error) {
	const q = `SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount
		FROM qnm.hull_manifest WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindHullManifestByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []HullManifest
	for rows.Next() {
		var r HullManifest
		if err := rows.Scan(&r.ManifestNo, &r.HullRef, &r.StatusCode, &r.TaxAmount, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullManifestByQuantity returns every hull manifest matching the quantity.
func (s *Store) FindHullManifestByQuantity(ctx context.Context, quantity int) ([]HullManifest, error) {
	const q = `SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount
		FROM qnm.hull_manifest WHERE quantity = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindHullManifestByQuantity: %w", err)
	}
	defer rows.Close()
	var out []HullManifest
	for rows.Next() {
		var r HullManifest
		if err := rows.Scan(&r.ManifestNo, &r.HullRef, &r.StatusCode, &r.TaxAmount, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

