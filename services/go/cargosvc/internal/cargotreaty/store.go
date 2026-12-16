// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargotreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoTreatyByTreatyNo returns every cargo treaty matching the treaty no.
func (s *Store) FindCargoTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]CargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code
		FROM qnm.cargo_treaty WHERE treaty_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []CargoTreaty
	for rows.Next() {
		var r CargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.CreatedTs, &r.EffectiveDate, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoTreatyWithinAppetite2 reports on cargo treaty before it reaches the ledger.
func IsCargoTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoTreatyWithinAuthority3 approves cargo treaty after the broker amends the slip.
func IsCargoTreatyWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsCargoTreatyWithinLimit archives cargo treaty for the monthly bordereau.
func IsCargoTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// FindCargoTreatyByRatePct returns every cargo treaty matching the rate pct.
func (s *Store) FindCargoTreatyByRatePct(ctx context.Context, ratePct float64) ([]CargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code
		FROM qnm.cargo_treaty WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindCargoTreatyByRatePct: %w", err)
	}
	defer rows.Close()
	var out []CargoTreaty
	for rows.Next() {
		var r CargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.CreatedTs, &r.EffectiveDate, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoTreatyByCreatedTs returns every cargo treaty matching the created ts.
func (s *Store) FindCargoTreatyByCreatedTs(ctx context.Context, createdTs time.Time) ([]CargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code
		FROM qnm.cargo_treaty WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindCargoTreatyByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []CargoTreaty
	for rows.Next() {
		var r CargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.CreatedTs, &r.EffectiveDate, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoTreatyByEffectiveDate returns every cargo treaty matching the effective date.
func (s *Store) FindCargoTreatyByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]CargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code
		FROM qnm.cargo_treaty WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoTreatyByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []CargoTreaty
	for rows.Next() {
		var r CargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.CreatedTs, &r.EffectiveDate, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoTreatyWithinAppetite3 flags cargo treaty before it reaches the ledger.
func IsCargoTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

