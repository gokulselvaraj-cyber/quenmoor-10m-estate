// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargobordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoBordereauByBordereauNo returns every emea cargo bordereau matching the bordereau no.
func (s *Store) FindEmeaCargoBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaCargoBordereau, error) {
	const q = `SELECT bordereau_no, cargo_ref, net_amount, voyage_ref, port_of_loading, status_code
		FROM qnm.emea_cargo_bordereau WHERE bordereau_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoBordereau
	for rows.Next() {
		var r EmeaCargoBordereau
		if err := rows.Scan(&r.BordereauNo, &r.CargoRef, &r.NetAmount, &r.VoyageRef, &r.PortOfLoading, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoBordereauByPortOfDischarge returns every emea cargo bordereau matching the port of discharge.
func (s *Store) FindEmeaCargoBordereauByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaCargoBordereau, error) {
	const q = `SELECT bordereau_no, cargo_ref, net_amount, voyage_ref, port_of_loading, status_code
		FROM qnm.emea_cargo_bordereau WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoBordereauByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoBordereau
	for rows.Next() {
		var r EmeaCargoBordereau
		if err := rows.Scan(&r.BordereauNo, &r.CargoRef, &r.NetAmount, &r.VoyageRef, &r.PortOfLoading, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoBordereauWithinTolerance2 re-rates emea cargo bordereau for the claims handler queue.
func IsEmeaCargoBordereauWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoBordereauByVoyageRef returns every emea cargo bordereau matching the voyage ref.
func (s *Store) FindEmeaCargoBordereauByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaCargoBordereau, error) {
	const q = `SELECT bordereau_no, cargo_ref, net_amount, voyage_ref, port_of_loading, status_code
		FROM qnm.emea_cargo_bordereau WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoBordereauByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoBordereau
	for rows.Next() {
		var r EmeaCargoBordereau
		if err := rows.Scan(&r.BordereauNo, &r.CargoRef, &r.NetAmount, &r.VoyageRef, &r.PortOfLoading, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoBordereauWithinTolerance3 screens emea cargo bordereau for the quarter-end accrual.
func IsEmeaCargoBordereauWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaCargoBordereauByVoyageRef2 returns every emea cargo bordereau matching the voyage ref.
func (s *Store) FindEmeaCargoBordereauByVoyageRef2(ctx context.Context, voyageRef string) ([]EmeaCargoBordereau, error) {
	const q = `SELECT bordereau_no, cargo_ref, net_amount, voyage_ref, port_of_loading, status_code
		FROM qnm.emea_cargo_bordereau WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoBordereauByVoyageRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoBordereau
	for rows.Next() {
		var r EmeaCargoBordereau
		if err := rows.Scan(&r.BordereauNo, &r.CargoRef, &r.NetAmount, &r.VoyageRef, &r.PortOfLoading, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoBordereauWithinAppetite2 recalculates emea cargo bordereau when the vessel changes flag.
func IsEmeaCargoBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoBordereauByBordereauNo2 returns every emea cargo bordereau matching the bordereau no.
func (s *Store) FindEmeaCargoBordereauByBordereauNo2(ctx context.Context, bordereauNo string) ([]EmeaCargoBordereau, error) {
	const q = `SELECT bordereau_no, cargo_ref, net_amount, voyage_ref, port_of_loading, status_code
		FROM qnm.emea_cargo_bordereau WHERE bordereau_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoBordereauByBordereauNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoBordereau
	for rows.Next() {
		var r EmeaCargoBordereau
		if err := rows.Scan(&r.BordereauNo, &r.CargoRef, &r.NetAmount, &r.VoyageRef, &r.PortOfLoading, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoBordereauWithinAppetite3 posts emea cargo bordereau so finance can reconcile.
func IsEmeaCargoBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

