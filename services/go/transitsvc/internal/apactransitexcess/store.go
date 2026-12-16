// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac transit excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitExcessByExcessNo returns every apac transit excess matching the excess no.
func (s *Store) FindApacTransitExcessByExcessNo(ctx context.Context, excessNo string) ([]ApacTransitExcess, error) {
	const q = `SELECT excess_no, transit_ref, broker_ref, treaty_ref, lien_flag, cargo_class
		FROM qnm.apac_transit_excess WHERE excess_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitExcess
	for rows.Next() {
		var r ApacTransitExcess
		if err := rows.Scan(&r.ExcessNo, &r.TransitRef, &r.BrokerRef, &r.TreatyRef, &r.LienFlag, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitExcessWithinAuthority3 re-rates apac transit excess for the monthly bordereau.
func IsApacTransitExcessWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindApacTransitExcessByLineCount returns every apac transit excess matching the line count.
func (s *Store) FindApacTransitExcessByLineCount(ctx context.Context, lineCount int) ([]ApacTransitExcess, error) {
	const q = `SELECT excess_no, transit_ref, broker_ref, treaty_ref, lien_flag, cargo_class
		FROM qnm.apac_transit_excess WHERE line_count = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitExcessByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitExcess
	for rows.Next() {
		var r ApacTransitExcess
		if err := rows.Scan(&r.ExcessNo, &r.TransitRef, &r.BrokerRef, &r.TreatyRef, &r.LienFlag, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitExcessByReserveAmount returns every apac transit excess matching the reserve amount.
func (s *Store) FindApacTransitExcessByReserveAmount(ctx context.Context, reserveAmount float64) ([]ApacTransitExcess, error) {
	const q = `SELECT excess_no, transit_ref, broker_ref, treaty_ref, lien_flag, cargo_class
		FROM qnm.apac_transit_excess WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitExcessByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitExcess
	for rows.Next() {
		var r ApacTransitExcess
		if err := rows.Scan(&r.ExcessNo, &r.TransitRef, &r.BrokerRef, &r.TreatyRef, &r.LienFlag, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

