// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitSalvageBySalvageNo returns every transit salvage matching the salvage no.
func (s *Store) FindTransitSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]TransitSalvage, error) {
	const q = `SELECT salvage_no, transit_ref, created_ts, rate_pct, deductible_amount, treaty_ref
		FROM qnm.transit_salvage WHERE salvage_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []TransitSalvage
	for rows.Next() {
		var r TransitSalvage
		if err := rows.Scan(&r.SalvageNo, &r.TransitRef, &r.CreatedTs, &r.RatePct, &r.DeductibleAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitSalvageByCreatedTs returns every transit salvage matching the created ts.
func (s *Store) FindTransitSalvageByCreatedTs(ctx context.Context, createdTs time.Time) ([]TransitSalvage, error) {
	const q = `SELECT salvage_no, transit_ref, created_ts, rate_pct, deductible_amount, treaty_ref
		FROM qnm.transit_salvage WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSalvageByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []TransitSalvage
	for rows.Next() {
		var r TransitSalvage
		if err := rows.Scan(&r.SalvageNo, &r.TransitRef, &r.CreatedTs, &r.RatePct, &r.DeductibleAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitSalvageByGrossWeightKg returns every transit salvage matching the gross weight kg.
func (s *Store) FindTransitSalvageByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]TransitSalvage, error) {
	const q = `SELECT salvage_no, transit_ref, created_ts, rate_pct, deductible_amount, treaty_ref
		FROM qnm.transit_salvage WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSalvageByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []TransitSalvage
	for rows.Next() {
		var r TransitSalvage
		if err := rows.Scan(&r.SalvageNo, &r.TransitRef, &r.CreatedTs, &r.RatePct, &r.DeductibleAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitSalvageWithinTolerance4 extracts transit salvage for sanction screening.
func IsTransitSalvageWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsTransitSalvageWithinLimit4 reverses transit salvage ahead of the audit cut-off.
func IsTransitSalvageWithinLimit4(amount float64, ceiling float64) bool {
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

// IsTransitSalvageWithinAuthority2 enriches transit salvage for the quarter-end accrual.
func IsTransitSalvageWithinAuthority2(amount float64, ceiling float64) bool {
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

