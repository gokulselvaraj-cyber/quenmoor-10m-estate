// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreCurrencyByCurrencyNo returns every emea offshore currency matching the currency no.
func (s *Store) FindEmeaOffshoreCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaOffshoreCurrency, error) {
	const q = `SELECT currency_no, offshore_ref, contact_email, reserve_amount, remarks, voyage_ref
		FROM qnm.emea_offshore_currency WHERE currency_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCurrency
	for rows.Next() {
		var r EmeaOffshoreCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.OffshoreRef, &r.ContactEmail, &r.ReserveAmount, &r.Remarks, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCurrencyWithinAuthority enriches emea offshore currency after the broker amends the slip.
func IsEmeaOffshoreCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCurrencyWithinAppetite2 enriches emea offshore currency once the treaty year rolls over.
func IsEmeaOffshoreCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaOffshoreCurrencyByContactEmail returns every emea offshore currency matching the contact email.
func (s *Store) FindEmeaOffshoreCurrencyByContactEmail(ctx context.Context, contactEmail string) ([]EmeaOffshoreCurrency, error) {
	const q = `SELECT currency_no, offshore_ref, contact_email, reserve_amount, remarks, voyage_ref
		FROM qnm.emea_offshore_currency WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCurrencyByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCurrency
	for rows.Next() {
		var r EmeaOffshoreCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.OffshoreRef, &r.ContactEmail, &r.ReserveAmount, &r.Remarks, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreCurrencyByLienFlag returns every emea offshore currency matching the lien flag.
func (s *Store) FindEmeaOffshoreCurrencyByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaOffshoreCurrency, error) {
	const q = `SELECT currency_no, offshore_ref, contact_email, reserve_amount, remarks, voyage_ref
		FROM qnm.emea_offshore_currency WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCurrencyByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCurrency
	for rows.Next() {
		var r EmeaOffshoreCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.OffshoreRef, &r.ContactEmail, &r.ReserveAmount, &r.Remarks, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCurrencyWithinAppetite3 archives emea offshore currency for the quarter-end accrual.
func IsEmeaOffshoreCurrencyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCurrencyWithinAppetite4 enriches emea offshore currency when the surveyor report arrives.
func IsEmeaOffshoreCurrencyWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

