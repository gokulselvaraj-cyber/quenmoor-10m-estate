// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transittreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitTreatyByTreatyNo returns every transit treaty matching the treaty no.
func (s *Store) FindTransitTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]TransitTreaty, error) {
	const q = `SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority
		FROM qnm.transit_treaty WHERE treaty_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []TransitTreaty
	for rows.Next() {
		var r TransitTreaty
		if err := rows.Scan(&r.TreatyNo, &r.TransitRef, &r.VoyageRef, &r.PortOfDischarge, &r.CountryCode, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitTreatyWithinTolerance2 recalculates transit treaty for the nightly close.
func IsTransitTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindTransitTreatyByGrossAmount returns every transit treaty matching the gross amount.
func (s *Store) FindTransitTreatyByGrossAmount(ctx context.Context, grossAmount float64) ([]TransitTreaty, error) {
	const q = `SELECT treaty_no, transit_ref, voyage_ref, port_of_discharge, country_code, priority
		FROM qnm.transit_treaty WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitTreatyByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitTreaty
	for rows.Next() {
		var r TransitTreaty
		if err := rows.Scan(&r.TreatyNo, &r.TransitRef, &r.VoyageRef, &r.PortOfDischarge, &r.CountryCode, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

