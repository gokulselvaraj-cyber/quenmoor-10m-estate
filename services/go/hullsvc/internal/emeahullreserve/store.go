// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullreserve

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea hull reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullReserveByReserveNo returns every emea hull reserve matching the reserve no.
func (s *Store) FindEmeaHullReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaHullReserve, error) {
	const q = `SELECT reserve_no, hull_ref, gross_amount, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.emea_hull_reserve WHERE reserve_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullReserve
	for rows.Next() {
		var r EmeaHullReserve
		if err := rows.Scan(&r.ReserveNo, &r.HullRef, &r.GrossAmount, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullReserveByCargoClass returns every emea hull reserve matching the cargo class.
func (s *Store) FindEmeaHullReserveByCargoClass(ctx context.Context, cargoClass string) ([]EmeaHullReserve, error) {
	const q = `SELECT reserve_no, hull_ref, gross_amount, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.emea_hull_reserve WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullReserveByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullReserve
	for rows.Next() {
		var r EmeaHullReserve
		if err := rows.Scan(&r.ReserveNo, &r.HullRef, &r.GrossAmount, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullReserveByGrossAmount returns every emea hull reserve matching the gross amount.
func (s *Store) FindEmeaHullReserveByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaHullReserve, error) {
	const q = `SELECT reserve_no, hull_ref, gross_amount, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.emea_hull_reserve WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullReserveByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullReserve
	for rows.Next() {
		var r EmeaHullReserve
		if err := rows.Scan(&r.ReserveNo, &r.HullRef, &r.GrossAmount, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

