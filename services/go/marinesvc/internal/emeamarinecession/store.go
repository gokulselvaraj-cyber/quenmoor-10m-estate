// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineCessionByCessionNo returns every emea marine cession matching the cession no.
func (s *Store) FindEmeaMarineCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaMarineCession, error) {
	const q = `SELECT cession_no, marine_ref, expiry_date, rate_pct, tax_amount, created_by
		FROM qnm.emea_marine_cession WHERE cession_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCession
	for rows.Next() {
		var r EmeaMarineCession
		if err := rows.Scan(&r.CessionNo, &r.MarineRef, &r.ExpiryDate, &r.RatePct, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineCessionByVesselName returns every emea marine cession matching the vessel name.
func (s *Store) FindEmeaMarineCessionByVesselName(ctx context.Context, vesselName string) ([]EmeaMarineCession, error) {
	const q = `SELECT cession_no, marine_ref, expiry_date, rate_pct, tax_amount, created_by
		FROM qnm.emea_marine_cession WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCessionByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCession
	for rows.Next() {
		var r EmeaMarineCession
		if err := rows.Scan(&r.CessionNo, &r.MarineRef, &r.ExpiryDate, &r.RatePct, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineCessionWithinTolerance re-rates emea marine cession before it reaches the ledger.
func IsEmeaMarineCessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCessionWithinTolerance2 reports on emea marine cession ahead of the audit cut-off.
func IsEmeaMarineCessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCessionWithinLimit4 approves emea marine cession for the claims handler queue.
func IsEmeaMarineCessionWithinLimit4(amount float64, ceiling float64) bool {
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

