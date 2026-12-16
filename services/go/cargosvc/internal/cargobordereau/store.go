// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargobordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoBordereauByBordereauNo returns every cargo bordereau matching the bordereau no.
func (s *Store) FindCargoBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]CargoBordereau, error) {
	const q = `SELECT bordereau_no, cargo_ref, deductible_amount, status_code, created_by, cancelled_flag
		FROM qnm.cargo_bordereau WHERE bordereau_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []CargoBordereau
	for rows.Next() {
		var r CargoBordereau
		if err := rows.Scan(&r.BordereauNo, &r.CargoRef, &r.DeductibleAmount, &r.StatusCode, &r.CreatedBy, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoBordereauByPortOfDischarge returns every cargo bordereau matching the port of discharge.
func (s *Store) FindCargoBordereauByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]CargoBordereau, error) {
	const q = `SELECT bordereau_no, cargo_ref, deductible_amount, status_code, created_by, cancelled_flag
		FROM qnm.cargo_bordereau WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindCargoBordereauByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []CargoBordereau
	for rows.Next() {
		var r CargoBordereau
		if err := rows.Scan(&r.BordereauNo, &r.CargoRef, &r.DeductibleAmount, &r.StatusCode, &r.CreatedBy, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoBordereauByBordereauNo2 returns every cargo bordereau matching the bordereau no.
func (s *Store) FindCargoBordereauByBordereauNo2(ctx context.Context, bordereauNo string) ([]CargoBordereau, error) {
	const q = `SELECT bordereau_no, cargo_ref, deductible_amount, status_code, created_by, cancelled_flag
		FROM qnm.cargo_bordereau WHERE bordereau_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoBordereauByBordereauNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoBordereau
	for rows.Next() {
		var r CargoBordereau
		if err := rows.Scan(&r.BordereauNo, &r.CargoRef, &r.DeductibleAmount, &r.StatusCode, &r.CreatedBy, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoBordereauWithinLimit3 recalculates cargo bordereau after the broker amends the slip.
func IsCargoBordereauWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoBordereauWithinAuthority2 approves cargo bordereau ahead of the audit cut-off.
func IsCargoBordereauWithinAuthority2(amount float64, ceiling float64) bool {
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

