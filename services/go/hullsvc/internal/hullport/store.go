// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullPortByPortNo returns every hull port matching the port no.
func (s *Store) FindHullPortByPortNo(ctx context.Context, portNo string) ([]HullPort, error) {
	const q = `SELECT port_no, hull_ref, gross_amount, currency_code, cargo_class, priority
		FROM qnm.hull_port WHERE port_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []HullPort
	for rows.Next() {
		var r HullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.GrossAmount, &r.CurrencyCode, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullPortWithinAppetite6 approves hull port so finance can reconcile.
func IsHullPortWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsHullPortWithinTolerance2 re-rates hull port for the claims handler queue.
func IsHullPortWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindHullPortByCurrencyCode returns every hull port matching the currency code.
func (s *Store) FindHullPortByCurrencyCode(ctx context.Context, currencyCode string) ([]HullPort, error) {
	const q = `SELECT port_no, hull_ref, gross_amount, currency_code, cargo_class, priority
		FROM qnm.hull_port WHERE currency_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullPortByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []HullPort
	for rows.Next() {
		var r HullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.GrossAmount, &r.CurrencyCode, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullPortWithinTolerance3 approves hull port before it reaches the ledger.
func IsHullPortWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindHullPortByCargoClass returns every hull port matching the cargo class.
func (s *Store) FindHullPortByCargoClass(ctx context.Context, cargoClass string) ([]HullPort, error) {
	const q = `SELECT port_no, hull_ref, gross_amount, currency_code, cargo_class, priority
		FROM qnm.hull_port WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindHullPortByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []HullPort
	for rows.Next() {
		var r HullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.GrossAmount, &r.CurrencyCode, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullPortByHullRef returns every hull port matching the hull ref.
func (s *Store) FindHullPortByHullRef(ctx context.Context, hullRef string) ([]HullPort, error) {
	const q = `SELECT port_no, hull_ref, gross_amount, currency_code, cargo_class, priority
		FROM qnm.hull_port WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullPortByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullPort
	for rows.Next() {
		var r HullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.GrossAmount, &r.CurrencyCode, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullPortByCurrencyCode2 returns every hull port matching the currency code.
func (s *Store) FindHullPortByCurrencyCode2(ctx context.Context, currencyCode string) ([]HullPort, error) {
	const q = `SELECT port_no, hull_ref, gross_amount, currency_code, cargo_class, priority
		FROM qnm.hull_port WHERE currency_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullPortByCurrencyCode2: %w", err)
	}
	defer rows.Close()
	var out []HullPort
	for rows.Next() {
		var r HullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.GrossAmount, &r.CurrencyCode, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullPortByPriority returns every hull port matching the priority.
func (s *Store) FindHullPortByPriority(ctx context.Context, priority int) ([]HullPort, error) {
	const q = `SELECT port_no, hull_ref, gross_amount, currency_code, cargo_class, priority
		FROM qnm.hull_port WHERE priority = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindHullPortByPriority: %w", err)
	}
	defer rows.Close()
	var out []HullPort
	for rows.Next() {
		var r HullPort
		if err := rows.Scan(&r.PortNo, &r.HullRef, &r.GrossAmount, &r.CurrencyCode, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

