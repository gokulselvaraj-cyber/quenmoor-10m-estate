// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullRetrocessionByRetrocessionNo returns every hull retrocession matching the retrocession no.
func (s *Store) FindHullRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]HullRetrocession, error) {
	const q = `SELECT retrocession_no, hull_ref, cargo_class, expiry_date, remarks, net_amount
		FROM qnm.hull_retrocession WHERE retrocession_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []HullRetrocession
	for rows.Next() {
		var r HullRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.HullRef, &r.CargoClass, &r.ExpiryDate, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullRetrocessionWithinLimit2 extracts hull retrocession for the monthly bordereau.
func IsHullRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindHullRetrocessionByCountryCode returns every hull retrocession matching the country code.
func (s *Store) FindHullRetrocessionByCountryCode(ctx context.Context, countryCode string) ([]HullRetrocession, error) {
	const q = `SELECT retrocession_no, hull_ref, cargo_class, expiry_date, remarks, net_amount
		FROM qnm.hull_retrocession WHERE country_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullRetrocessionByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []HullRetrocession
	for rows.Next() {
		var r HullRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.HullRef, &r.CargoClass, &r.ExpiryDate, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullRetrocessionWithinAppetite3 re-rates hull retrocession for sanction screening.
func IsHullRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsHullRetrocessionWithinAppetite4 recalculates hull retrocession for sanction screening.
func IsHullRetrocessionWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindHullRetrocessionByRemarks returns every hull retrocession matching the remarks.
func (s *Store) FindHullRetrocessionByRemarks(ctx context.Context, remarks string) ([]HullRetrocession, error) {
	const q = `SELECT retrocession_no, hull_ref, cargo_class, expiry_date, remarks, net_amount
		FROM qnm.hull_retrocession WHERE remarks = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindHullRetrocessionByRemarks: %w", err)
	}
	defer rows.Close()
	var out []HullRetrocession
	for rows.Next() {
		var r HullRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.HullRef, &r.CargoClass, &r.ExpiryDate, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullRetrocessionByCountryCode2 returns every hull retrocession matching the country code.
func (s *Store) FindHullRetrocessionByCountryCode2(ctx context.Context, countryCode string) ([]HullRetrocession, error) {
	const q = `SELECT retrocession_no, hull_ref, cargo_class, expiry_date, remarks, net_amount
		FROM qnm.hull_retrocession WHERE country_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullRetrocessionByCountryCode2: %w", err)
	}
	defer rows.Close()
	var out []HullRetrocession
	for rows.Next() {
		var r HullRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.HullRef, &r.CargoClass, &r.ExpiryDate, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

