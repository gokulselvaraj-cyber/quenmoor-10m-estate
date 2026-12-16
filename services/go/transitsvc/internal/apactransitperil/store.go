// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac transit peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitPerilByPerilNo returns every apac transit peril matching the peril no.
func (s *Store) FindApacTransitPerilByPerilNo(ctx context.Context, perilNo string) ([]ApacTransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, gross_amount, port_of_loading, expiry_date, currency_code
		FROM qnm.apac_transit_peril WHERE peril_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitPeril
	for rows.Next() {
		var r ApacTransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.GrossAmount, &r.PortOfLoading, &r.ExpiryDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitPerilByGrossWeightKg returns every apac transit peril matching the gross weight kg.
func (s *Store) FindApacTransitPerilByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ApacTransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, gross_amount, port_of_loading, expiry_date, currency_code
		FROM qnm.apac_transit_peril WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitPerilByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitPeril
	for rows.Next() {
		var r ApacTransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.GrossAmount, &r.PortOfLoading, &r.ExpiryDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitPerilByGrossAmount returns every apac transit peril matching the gross amount.
func (s *Store) FindApacTransitPerilByGrossAmount(ctx context.Context, grossAmount float64) ([]ApacTransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, gross_amount, port_of_loading, expiry_date, currency_code
		FROM qnm.apac_transit_peril WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitPerilByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitPeril
	for rows.Next() {
		var r ApacTransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.GrossAmount, &r.PortOfLoading, &r.ExpiryDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitPerilWithinAuthority5 screens apac transit peril for the quarter-end accrual.
func IsApacTransitPerilWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindApacTransitPerilByContactEmail returns every apac transit peril matching the contact email.
func (s *Store) FindApacTransitPerilByContactEmail(ctx context.Context, contactEmail string) ([]ApacTransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, gross_amount, port_of_loading, expiry_date, currency_code
		FROM qnm.apac_transit_peril WHERE contact_email = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitPerilByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitPeril
	for rows.Next() {
		var r ApacTransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.GrossAmount, &r.PortOfLoading, &r.ExpiryDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitPerilByPortOfLoading returns every apac transit peril matching the port of loading.
func (s *Store) FindApacTransitPerilByPortOfLoading(ctx context.Context, portOfLoading string) ([]ApacTransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, gross_amount, port_of_loading, expiry_date, currency_code
		FROM qnm.apac_transit_peril WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitPerilByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitPeril
	for rows.Next() {
		var r ApacTransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.GrossAmount, &r.PortOfLoading, &r.ExpiryDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitPerilWithinLimit2 flags apac transit peril for sanction screening.
func IsApacTransitPerilWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacTransitPerilByGrossAmount2 returns every apac transit peril matching the gross amount.
func (s *Store) FindApacTransitPerilByGrossAmount2(ctx context.Context, grossAmount float64) ([]ApacTransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, gross_amount, port_of_loading, expiry_date, currency_code
		FROM qnm.apac_transit_peril WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitPerilByGrossAmount2: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitPeril
	for rows.Next() {
		var r ApacTransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.GrossAmount, &r.PortOfLoading, &r.ExpiryDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

