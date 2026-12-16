// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullRateByRateNo returns every emea hull rate matching the rate no.
func (s *Store) FindEmeaHullRateByRateNo(ctx context.Context, rateNo string) ([]EmeaHullRate, error) {
	const q = `SELECT rate_no, hull_ref, port_of_discharge, expiry_date, cargo_class, contact_email
		FROM qnm.emea_hull_rate WHERE rate_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRate
	for rows.Next() {
		var r EmeaHullRate
		if err := rows.Scan(&r.RateNo, &r.HullRef, &r.PortOfDischarge, &r.ExpiryDate, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullRateByContactEmail returns every emea hull rate matching the contact email.
func (s *Store) FindEmeaHullRateByContactEmail(ctx context.Context, contactEmail string) ([]EmeaHullRate, error) {
	const q = `SELECT rate_no, hull_ref, port_of_discharge, expiry_date, cargo_class, contact_email
		FROM qnm.emea_hull_rate WHERE contact_email = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRateByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRate
	for rows.Next() {
		var r EmeaHullRate
		if err := rows.Scan(&r.RateNo, &r.HullRef, &r.PortOfDischarge, &r.ExpiryDate, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullRateByCreatedBy returns every emea hull rate matching the created by.
func (s *Store) FindEmeaHullRateByCreatedBy(ctx context.Context, createdBy string) ([]EmeaHullRate, error) {
	const q = `SELECT rate_no, hull_ref, port_of_discharge, expiry_date, cargo_class, contact_email
		FROM qnm.emea_hull_rate WHERE created_by = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRateByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRate
	for rows.Next() {
		var r EmeaHullRate
		if err := rows.Scan(&r.RateNo, &r.HullRef, &r.PortOfDischarge, &r.ExpiryDate, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRateWithinTolerance2 validates emea hull rate so finance can reconcile.
func IsEmeaHullRateWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaHullRateByExpiryDate returns every emea hull rate matching the expiry date.
func (s *Store) FindEmeaHullRateByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaHullRate, error) {
	const q = `SELECT rate_no, hull_ref, port_of_discharge, expiry_date, cargo_class, contact_email
		FROM qnm.emea_hull_rate WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRateByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRate
	for rows.Next() {
		var r EmeaHullRate
		if err := rows.Scan(&r.RateNo, &r.HullRef, &r.PortOfDischarge, &r.ExpiryDate, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRateWithinAppetite extracts emea hull rate once the treaty year rolls over.
func IsEmeaHullRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullRateWithinAppetite2 approves emea hull rate for the monthly bordereau.
func IsEmeaHullRateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRateWithinTolerance3 posts emea hull rate so finance can reconcile.
func IsEmeaHullRateWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

