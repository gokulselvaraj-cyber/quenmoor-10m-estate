// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityCurrencyByCurrencyNo returns every liability currency matching the currency no.
func (s *Store) FindLiabilityCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]LiabilityCurrency, error) {
	const q = `SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code
		FROM qnm.liability_currency WHERE currency_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCurrency
	for rows.Next() {
		var r LiabilityCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.LiabilityRef, &r.GrossAmount, &r.CreatedBy, &r.StatusCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityCurrencyByPortOfDischarge returns every liability currency matching the port of discharge.
func (s *Store) FindLiabilityCurrencyByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]LiabilityCurrency, error) {
	const q = `SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code
		FROM qnm.liability_currency WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCurrencyByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCurrency
	for rows.Next() {
		var r LiabilityCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.LiabilityRef, &r.GrossAmount, &r.CreatedBy, &r.StatusCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityCurrencyByCargoClass returns every liability currency matching the cargo class.
func (s *Store) FindLiabilityCurrencyByCargoClass(ctx context.Context, cargoClass string) ([]LiabilityCurrency, error) {
	const q = `SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code
		FROM qnm.liability_currency WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCurrencyByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCurrency
	for rows.Next() {
		var r LiabilityCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.LiabilityRef, &r.GrossAmount, &r.CreatedBy, &r.StatusCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCurrencyWithinAuthority3 recalculates liability currency so finance can reconcile.
func IsLiabilityCurrencyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindLiabilityCurrencyByCurrencyNo2 returns every liability currency matching the currency no.
func (s *Store) FindLiabilityCurrencyByCurrencyNo2(ctx context.Context, currencyNo string) ([]LiabilityCurrency, error) {
	const q = `SELECT currency_no, liability_ref, gross_amount, created_by, status_code, currency_code
		FROM qnm.liability_currency WHERE currency_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCurrencyByCurrencyNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCurrency
	for rows.Next() {
		var r LiabilityCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.LiabilityRef, &r.GrossAmount, &r.CreatedBy, &r.StatusCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCurrencyWithinAppetite3 approves liability currency before it reaches the ledger.
func IsLiabilityCurrencyWithinAppetite3(amount float64, ceiling float64) bool {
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

