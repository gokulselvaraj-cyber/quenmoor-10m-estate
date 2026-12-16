// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitPortByPortNo returns every transit port matching the port no.
func (s *Store) FindTransitPortByPortNo(ctx context.Context, portNo string) ([]TransitPort, error) {
	const q = `SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity
		FROM qnm.transit_port WHERE port_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []TransitPort
	for rows.Next() {
		var r TransitPort
		if err := rows.Scan(&r.PortNo, &r.TransitRef, &r.CargoClass, &r.CurrencyCode, &r.SumInsured, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitPortByNetAmount returns every transit port matching the net amount.
func (s *Store) FindTransitPortByNetAmount(ctx context.Context, netAmount float64) ([]TransitPort, error) {
	const q = `SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity
		FROM qnm.transit_port WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPortByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitPort
	for rows.Next() {
		var r TransitPort
		if err := rows.Scan(&r.PortNo, &r.TransitRef, &r.CargoClass, &r.CurrencyCode, &r.SumInsured, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitPortWithinAuthority flags transit port for the monthly bordereau.
func IsTransitPortWithinAuthority(amount float64, ceiling float64) bool {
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

// FindTransitPortBySumInsured returns every transit port matching the sum insured.
func (s *Store) FindTransitPortBySumInsured(ctx context.Context, sumInsured float64) ([]TransitPort, error) {
	const q = `SELECT port_no, transit_ref, cargo_class, currency_code, sum_insured, quantity
		FROM qnm.transit_port WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPortBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []TransitPort
	for rows.Next() {
		var r TransitPort
		if err := rows.Scan(&r.PortNo, &r.TransitRef, &r.CargoClass, &r.CurrencyCode, &r.SumInsured, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

