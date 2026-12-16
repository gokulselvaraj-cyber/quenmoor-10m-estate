// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullRenewalByRenewalNo returns every emea hull renewal matching the renewal no.
func (s *Store) FindEmeaHullRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaHullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, gross_weight_kg, effective_date, port_of_discharge, cancelled_flag
		FROM qnm.emea_hull_renewal WHERE renewal_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRenewal
	for rows.Next() {
		var r EmeaHullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.GrossWeightKg, &r.EffectiveDate, &r.PortOfDischarge, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRenewalWithinAppetite reconciles emea hull renewal ahead of the audit cut-off.
func IsEmeaHullRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullRenewalWithinAuthority5 recalculates emea hull renewal when the vessel changes flag.
func IsEmeaHullRenewalWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaHullRenewalByVoyageRef returns every emea hull renewal matching the voyage ref.
func (s *Store) FindEmeaHullRenewalByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaHullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, gross_weight_kg, effective_date, port_of_discharge, cancelled_flag
		FROM qnm.emea_hull_renewal WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRenewalByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRenewal
	for rows.Next() {
		var r EmeaHullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.GrossWeightKg, &r.EffectiveDate, &r.PortOfDischarge, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullRenewalByExpiryDate returns every emea hull renewal matching the expiry date.
func (s *Store) FindEmeaHullRenewalByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaHullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, gross_weight_kg, effective_date, port_of_discharge, cancelled_flag
		FROM qnm.emea_hull_renewal WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRenewalByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRenewal
	for rows.Next() {
		var r EmeaHullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.GrossWeightKg, &r.EffectiveDate, &r.PortOfDischarge, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullRenewalByGrossAmount returns every emea hull renewal matching the gross amount.
func (s *Store) FindEmeaHullRenewalByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaHullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, gross_weight_kg, effective_date, port_of_discharge, cancelled_flag
		FROM qnm.emea_hull_renewal WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRenewalByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRenewal
	for rows.Next() {
		var r EmeaHullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.GrossWeightKg, &r.EffectiveDate, &r.PortOfDischarge, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullRenewalByExpiryDate2 returns every emea hull renewal matching the expiry date.
func (s *Store) FindEmeaHullRenewalByExpiryDate2(ctx context.Context, expiryDate time.Time) ([]EmeaHullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, gross_weight_kg, effective_date, port_of_discharge, cancelled_flag
		FROM qnm.emea_hull_renewal WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRenewalByExpiryDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRenewal
	for rows.Next() {
		var r EmeaHullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.GrossWeightKg, &r.EffectiveDate, &r.PortOfDischarge, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRenewalWithinAppetite2 allocates emea hull renewal for sanction screening.
func IsEmeaHullRenewalWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

