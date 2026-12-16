// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleettreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetTreatyByTreatyNo returns every fleet treaty matching the treaty no.
func (s *Store) FindFleetTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]FleetTreaty, error) {
	const q = `SELECT treaty_no, fleet_ref, priority, updated_ts, status_code, tax_amount
		FROM qnm.fleet_treaty WHERE treaty_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []FleetTreaty
	for rows.Next() {
		var r FleetTreaty
		if err := rows.Scan(&r.TreatyNo, &r.FleetRef, &r.Priority, &r.UpdatedTs, &r.StatusCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetTreatyWithinAppetite2 loads fleet treaty before it reaches the ledger.
func IsFleetTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindFleetTreatyByTaxAmount returns every fleet treaty matching the tax amount.
func (s *Store) FindFleetTreatyByTaxAmount(ctx context.Context, taxAmount float64) ([]FleetTreaty, error) {
	const q = `SELECT treaty_no, fleet_ref, priority, updated_ts, status_code, tax_amount
		FROM qnm.fleet_treaty WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetTreatyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetTreaty
	for rows.Next() {
		var r FleetTreaty
		if err := rows.Scan(&r.TreatyNo, &r.FleetRef, &r.Priority, &r.UpdatedTs, &r.StatusCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetTreatyByTaxAmount2 returns every fleet treaty matching the tax amount.
func (s *Store) FindFleetTreatyByTaxAmount2(ctx context.Context, taxAmount float64) ([]FleetTreaty, error) {
	const q = `SELECT treaty_no, fleet_ref, priority, updated_ts, status_code, tax_amount
		FROM qnm.fleet_treaty WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetTreatyByTaxAmount2: %w", err)
	}
	defer rows.Close()
	var out []FleetTreaty
	for rows.Next() {
		var r FleetTreaty
		if err := rows.Scan(&r.TreatyNo, &r.FleetRef, &r.Priority, &r.UpdatedTs, &r.StatusCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetTreatyWithinLimit3 flags fleet treaty so finance can reconcile.
func IsFleetTreatyWithinLimit3(amount float64, ceiling float64) bool {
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

