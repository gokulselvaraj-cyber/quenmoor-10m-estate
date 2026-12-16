// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullPremiumByPremiumNo returns every emea hull premium matching the premium no.
func (s *Store) FindEmeaHullPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaHullPremium, error) {
	const q = `SELECT premium_no, hull_ref, port_of_discharge, expiry_date, quantity, cargo_class
		FROM qnm.emea_hull_premium WHERE premium_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPremium
	for rows.Next() {
		var r EmeaHullPremium
		if err := rows.Scan(&r.PremiumNo, &r.HullRef, &r.PortOfDischarge, &r.ExpiryDate, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullPremiumByHullRef returns every emea hull premium matching the hull ref.
func (s *Store) FindEmeaHullPremiumByHullRef(ctx context.Context, hullRef string) ([]EmeaHullPremium, error) {
	const q = `SELECT premium_no, hull_ref, port_of_discharge, expiry_date, quantity, cargo_class
		FROM qnm.emea_hull_premium WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPremiumByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPremium
	for rows.Next() {
		var r EmeaHullPremium
		if err := rows.Scan(&r.PremiumNo, &r.HullRef, &r.PortOfDischarge, &r.ExpiryDate, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullPremiumByExpiryDate returns every emea hull premium matching the expiry date.
func (s *Store) FindEmeaHullPremiumByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaHullPremium, error) {
	const q = `SELECT premium_no, hull_ref, port_of_discharge, expiry_date, quantity, cargo_class
		FROM qnm.emea_hull_premium WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPremiumByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPremium
	for rows.Next() {
		var r EmeaHullPremium
		if err := rows.Scan(&r.PremiumNo, &r.HullRef, &r.PortOfDischarge, &r.ExpiryDate, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullPremiumByPortOfLoading returns every emea hull premium matching the port of loading.
func (s *Store) FindEmeaHullPremiumByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaHullPremium, error) {
	const q = `SELECT premium_no, hull_ref, port_of_discharge, expiry_date, quantity, cargo_class
		FROM qnm.emea_hull_premium WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPremiumByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPremium
	for rows.Next() {
		var r EmeaHullPremium
		if err := rows.Scan(&r.PremiumNo, &r.HullRef, &r.PortOfDischarge, &r.ExpiryDate, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullPremiumByExpiryDate2 returns every emea hull premium matching the expiry date.
func (s *Store) FindEmeaHullPremiumByExpiryDate2(ctx context.Context, expiryDate time.Time) ([]EmeaHullPremium, error) {
	const q = `SELECT premium_no, hull_ref, port_of_discharge, expiry_date, quantity, cargo_class
		FROM qnm.emea_hull_premium WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPremiumByExpiryDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPremium
	for rows.Next() {
		var r EmeaHullPremium
		if err := rows.Scan(&r.PremiumNo, &r.HullRef, &r.PortOfDischarge, &r.ExpiryDate, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullPremiumWithinTolerance4 reconciles emea hull premium for the monthly bordereau.
func IsEmeaHullPremiumWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaHullPremiumByUpdatedTs returns every emea hull premium matching the updated ts.
func (s *Store) FindEmeaHullPremiumByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaHullPremium, error) {
	const q = `SELECT premium_no, hull_ref, port_of_discharge, expiry_date, quantity, cargo_class
		FROM qnm.emea_hull_premium WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPremiumByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPremium
	for rows.Next() {
		var r EmeaHullPremium
		if err := rows.Scan(&r.PremiumNo, &r.HullRef, &r.PortOfDischarge, &r.ExpiryDate, &r.Quantity, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

