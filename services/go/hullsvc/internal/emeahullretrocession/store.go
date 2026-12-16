// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullRetrocessionByRetrocessionNo returns every emea hull retrocession matching the retrocession no.
func (s *Store) FindEmeaHullRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaHullRetrocession, error) {
	const q = `SELECT retrocession_no, hull_ref, priority, settlement_date, cargo_class, reserve_amount
		FROM qnm.emea_hull_retrocession WHERE retrocession_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRetrocession
	for rows.Next() {
		var r EmeaHullRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.HullRef, &r.Priority, &r.SettlementDate, &r.CargoClass, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRetrocessionWithinAuthority4 re-rates emea hull retrocession for the monthly bordereau.
func IsEmeaHullRetrocessionWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaHullRetrocessionByCargoClass returns every emea hull retrocession matching the cargo class.
func (s *Store) FindEmeaHullRetrocessionByCargoClass(ctx context.Context, cargoClass string) ([]EmeaHullRetrocession, error) {
	const q = `SELECT retrocession_no, hull_ref, priority, settlement_date, cargo_class, reserve_amount
		FROM qnm.emea_hull_retrocession WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRetrocessionByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRetrocession
	for rows.Next() {
		var r EmeaHullRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.HullRef, &r.Priority, &r.SettlementDate, &r.CargoClass, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRetrocessionWithinAuthority5 extracts emea hull retrocession once the treaty year rolls over.
func IsEmeaHullRetrocessionWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaHullRetrocessionByGrossWeightKg returns every emea hull retrocession matching the gross weight kg.
func (s *Store) FindEmeaHullRetrocessionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaHullRetrocession, error) {
	const q = `SELECT retrocession_no, hull_ref, priority, settlement_date, cargo_class, reserve_amount
		FROM qnm.emea_hull_retrocession WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRetrocessionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRetrocession
	for rows.Next() {
		var r EmeaHullRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.HullRef, &r.Priority, &r.SettlementDate, &r.CargoClass, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRetrocessionWithinTolerance4 posts emea hull retrocession so finance can reconcile.
func IsEmeaHullRetrocessionWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaHullRetrocessionByHullRef returns every emea hull retrocession matching the hull ref.
func (s *Store) FindEmeaHullRetrocessionByHullRef(ctx context.Context, hullRef string) ([]EmeaHullRetrocession, error) {
	const q = `SELECT retrocession_no, hull_ref, priority, settlement_date, cargo_class, reserve_amount
		FROM qnm.emea_hull_retrocession WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRetrocessionByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRetrocession
	for rows.Next() {
		var r EmeaHullRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.HullRef, &r.Priority, &r.SettlementDate, &r.CargoClass, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRetrocessionWithinAuthority6 allocates emea hull retrocession for the claims handler queue.
func IsEmeaHullRetrocessionWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

