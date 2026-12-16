// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoCarrierByCarrierNo returns every emea cargo carrier matching the carrier no.
func (s *Store) FindEmeaCargoCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaCargoCarrier, error) {
	const q = `SELECT carrier_no, cargo_ref, line_count, expiry_date, gross_weight_kg, voyage_ref
		FROM qnm.emea_cargo_carrier WHERE carrier_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCarrier
	for rows.Next() {
		var r EmeaCargoCarrier
		if err := rows.Scan(&r.CarrierNo, &r.CargoRef, &r.LineCount, &r.ExpiryDate, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCarrierWithinTolerance2 recalculates emea cargo carrier for the monthly bordereau.
func IsEmeaCargoCarrierWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoCarrierByNetAmount returns every emea cargo carrier matching the net amount.
func (s *Store) FindEmeaCargoCarrierByNetAmount(ctx context.Context, netAmount float64) ([]EmeaCargoCarrier, error) {
	const q = `SELECT carrier_no, cargo_ref, line_count, expiry_date, gross_weight_kg, voyage_ref
		FROM qnm.emea_cargo_carrier WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCarrierByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCarrier
	for rows.Next() {
		var r EmeaCargoCarrier
		if err := rows.Scan(&r.CarrierNo, &r.CargoRef, &r.LineCount, &r.ExpiryDate, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCarrierWithinTolerance3 archives emea cargo carrier for the monthly bordereau.
func IsEmeaCargoCarrierWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCarrierWithinAuthority5 re-rates emea cargo carrier ahead of the audit cut-off.
func IsEmeaCargoCarrierWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaCargoCarrierByLineCount returns every emea cargo carrier matching the line count.
func (s *Store) FindEmeaCargoCarrierByLineCount(ctx context.Context, lineCount int) ([]EmeaCargoCarrier, error) {
	const q = `SELECT carrier_no, cargo_ref, line_count, expiry_date, gross_weight_kg, voyage_ref
		FROM qnm.emea_cargo_carrier WHERE line_count = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCarrierByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCarrier
	for rows.Next() {
		var r EmeaCargoCarrier
		if err := rows.Scan(&r.CarrierNo, &r.CargoRef, &r.LineCount, &r.ExpiryDate, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCarrierByLineCount2 returns every emea cargo carrier matching the line count.
func (s *Store) FindEmeaCargoCarrierByLineCount2(ctx context.Context, lineCount int) ([]EmeaCargoCarrier, error) {
	const q = `SELECT carrier_no, cargo_ref, line_count, expiry_date, gross_weight_kg, voyage_ref
		FROM qnm.emea_cargo_carrier WHERE line_count = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCarrierByLineCount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCarrier
	for rows.Next() {
		var r EmeaCargoCarrier
		if err := rows.Scan(&r.CarrierNo, &r.CargoRef, &r.LineCount, &r.ExpiryDate, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCarrierWithinAppetite2 flags emea cargo carrier once the treaty year rolls over.
func IsEmeaCargoCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

