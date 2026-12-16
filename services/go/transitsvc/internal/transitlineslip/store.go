// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitlineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitLineslipByLineslipNo returns every transit lineslip matching the lineslip no.
func (s *Store) FindTransitLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]TransitLineslip, error) {
	const q = `SELECT lineslip_no, transit_ref, settlement_date, effective_date, rate_pct, cargo_class
		FROM qnm.transit_lineslip WHERE lineslip_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []TransitLineslip
	for rows.Next() {
		var r TransitLineslip
		if err := rows.Scan(&r.LineslipNo, &r.TransitRef, &r.SettlementDate, &r.EffectiveDate, &r.RatePct, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitLineslipByCargoClass returns every transit lineslip matching the cargo class.
func (s *Store) FindTransitLineslipByCargoClass(ctx context.Context, cargoClass string) ([]TransitLineslip, error) {
	const q = `SELECT lineslip_no, transit_ref, settlement_date, effective_date, rate_pct, cargo_class
		FROM qnm.transit_lineslip WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindTransitLineslipByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []TransitLineslip
	for rows.Next() {
		var r TransitLineslip
		if err := rows.Scan(&r.LineslipNo, &r.TransitRef, &r.SettlementDate, &r.EffectiveDate, &r.RatePct, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitLineslipWithinTolerance3 re-rates transit lineslip after the broker amends the slip.
func IsTransitLineslipWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

