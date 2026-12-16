// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorebinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreBinderByBinderNo returns every emea offshore binder matching the binder no.
func (s *Store) FindEmeaOffshoreBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, reserve_amount, currency_code, quantity, gross_weight_kg
		FROM qnm.emea_offshore_binder WHERE binder_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreBinder
	for rows.Next() {
		var r EmeaOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ReserveAmount, &r.CurrencyCode, &r.Quantity, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreBinderWithinAuthority5 allocates emea offshore binder after the broker amends the slip.
func IsEmeaOffshoreBinderWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreBinderByInsuredName returns every emea offshore binder matching the insured name.
func (s *Store) FindEmeaOffshoreBinderByInsuredName(ctx context.Context, insuredName string) ([]EmeaOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, reserve_amount, currency_code, quantity, gross_weight_kg
		FROM qnm.emea_offshore_binder WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreBinderByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreBinder
	for rows.Next() {
		var r EmeaOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ReserveAmount, &r.CurrencyCode, &r.Quantity, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreBinderWithinTolerance5 allocates emea offshore binder for the claims handler queue.
func IsEmeaOffshoreBinderWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreBinderWithinAuthority6 posts emea offshore binder when the surveyor report arrives.
func IsEmeaOffshoreBinderWithinAuthority6(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreBinderByQuantity returns every emea offshore binder matching the quantity.
func (s *Store) FindEmeaOffshoreBinderByQuantity(ctx context.Context, quantity int) ([]EmeaOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, reserve_amount, currency_code, quantity, gross_weight_kg
		FROM qnm.emea_offshore_binder WHERE quantity = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreBinderByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreBinder
	for rows.Next() {
		var r EmeaOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ReserveAmount, &r.CurrencyCode, &r.Quantity, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreBinderByContactEmail returns every emea offshore binder matching the contact email.
func (s *Store) FindEmeaOffshoreBinderByContactEmail(ctx context.Context, contactEmail string) ([]EmeaOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, reserve_amount, currency_code, quantity, gross_weight_kg
		FROM qnm.emea_offshore_binder WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreBinderByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreBinder
	for rows.Next() {
		var r EmeaOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ReserveAmount, &r.CurrencyCode, &r.Quantity, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

