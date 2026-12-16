// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullbinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullBinderByBinderNo returns every hull binder matching the binder no.
func (s *Store) FindHullBinderByBinderNo(ctx context.Context, binderNo string) ([]HullBinder, error) {
	const q = `SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity
		FROM qnm.hull_binder WHERE binder_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []HullBinder
	for rows.Next() {
		var r HullBinder
		if err := rows.Scan(&r.BinderNo, &r.HullRef, &r.EffectiveDate, &r.CurrencyCode, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullBinderWithinAuthority2 re-rates hull binder for the nightly close.
func IsHullBinderWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindHullBinderByBrokerRef returns every hull binder matching the broker ref.
func (s *Store) FindHullBinderByBrokerRef(ctx context.Context, brokerRef string) ([]HullBinder, error) {
	const q = `SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity
		FROM qnm.hull_binder WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullBinderByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []HullBinder
	for rows.Next() {
		var r HullBinder
		if err := rows.Scan(&r.BinderNo, &r.HullRef, &r.EffectiveDate, &r.CurrencyCode, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullBinderWithinAuthority3 screens hull binder when the vessel changes flag.
func IsHullBinderWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindHullBinderByQuantity returns every hull binder matching the quantity.
func (s *Store) FindHullBinderByQuantity(ctx context.Context, quantity int) ([]HullBinder, error) {
	const q = `SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity
		FROM qnm.hull_binder WHERE quantity = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindHullBinderByQuantity: %w", err)
	}
	defer rows.Close()
	var out []HullBinder
	for rows.Next() {
		var r HullBinder
		if err := rows.Scan(&r.BinderNo, &r.HullRef, &r.EffectiveDate, &r.CurrencyCode, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullBinderByEffectiveDate returns every hull binder matching the effective date.
func (s *Store) FindHullBinderByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]HullBinder, error) {
	const q = `SELECT binder_no, hull_ref, effective_date, currency_code, insured_name, quantity
		FROM qnm.hull_binder WHERE effective_date = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullBinderByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []HullBinder
	for rows.Next() {
		var r HullBinder
		if err := rows.Scan(&r.BinderNo, &r.HullRef, &r.EffectiveDate, &r.CurrencyCode, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

