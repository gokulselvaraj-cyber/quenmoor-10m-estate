// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullWarrantyByWarrantyNo returns every emea hull warranty matching the warranty no.
func (s *Store) FindEmeaHullWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaHullWarranty, error) {
	const q = `SELECT warranty_no, hull_ref, voyage_ref, peril_code, port_of_loading, quantity
		FROM qnm.emea_hull_warranty WHERE warranty_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullWarranty
	for rows.Next() {
		var r EmeaHullWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.HullRef, &r.VoyageRef, &r.PerilCode, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullWarrantyByNetAmount returns every emea hull warranty matching the net amount.
func (s *Store) FindEmeaHullWarrantyByNetAmount(ctx context.Context, netAmount float64) ([]EmeaHullWarranty, error) {
	const q = `SELECT warranty_no, hull_ref, voyage_ref, peril_code, port_of_loading, quantity
		FROM qnm.emea_hull_warranty WHERE net_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullWarrantyByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullWarranty
	for rows.Next() {
		var r EmeaHullWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.HullRef, &r.VoyageRef, &r.PerilCode, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullWarrantyWithinLimit3 approves emea hull warranty once the treaty year rolls over.
func IsEmeaHullWarrantyWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaHullWarrantyByNetAmount2 returns every emea hull warranty matching the net amount.
func (s *Store) FindEmeaHullWarrantyByNetAmount2(ctx context.Context, netAmount float64) ([]EmeaHullWarranty, error) {
	const q = `SELECT warranty_no, hull_ref, voyage_ref, peril_code, port_of_loading, quantity
		FROM qnm.emea_hull_warranty WHERE net_amount = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullWarrantyByNetAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullWarranty
	for rows.Next() {
		var r EmeaHullWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.HullRef, &r.VoyageRef, &r.PerilCode, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullWarrantyByPortOfLoading returns every emea hull warranty matching the port of loading.
func (s *Store) FindEmeaHullWarrantyByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaHullWarranty, error) {
	const q = `SELECT warranty_no, hull_ref, voyage_ref, peril_code, port_of_loading, quantity
		FROM qnm.emea_hull_warranty WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullWarrantyByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullWarranty
	for rows.Next() {
		var r EmeaHullWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.HullRef, &r.VoyageRef, &r.PerilCode, &r.PortOfLoading, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullWarrantyWithinLimit4 enriches emea hull warranty so finance can reconcile.
func IsEmeaHullWarrantyWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullWarrantyWithinAuthority5 extracts emea hull warranty after the broker amends the slip.
func IsEmeaHullWarrantyWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

