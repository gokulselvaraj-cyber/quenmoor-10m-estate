// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceCurrencyByCurrencyNo returns every emea reinsurance currency matching the currency no.
func (s *Store) FindEmeaReinsuranceCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaReinsuranceCurrency, error) {
	const q = `SELECT currency_no, reinsurance_ref, lien_flag, port_of_loading, approved_flag, gross_weight_kg
		FROM qnm.emea_reinsurance_currency WHERE currency_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCurrency
	for rows.Next() {
		var r EmeaReinsuranceCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.ReinsuranceRef, &r.LienFlag, &r.PortOfLoading, &r.ApprovedFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceCurrencyByReinsuranceRef returns every emea reinsurance currency matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceCurrencyByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceCurrency, error) {
	const q = `SELECT currency_no, reinsurance_ref, lien_flag, port_of_loading, approved_flag, gross_weight_kg
		FROM qnm.emea_reinsurance_currency WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCurrencyByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCurrency
	for rows.Next() {
		var r EmeaReinsuranceCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.ReinsuranceRef, &r.LienFlag, &r.PortOfLoading, &r.ApprovedFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCurrencyWithinTolerance4 reconciles emea reinsurance currency for the claims handler queue.
func IsEmeaReinsuranceCurrencyWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceCurrencyByReserveAmount returns every emea reinsurance currency matching the reserve amount.
func (s *Store) FindEmeaReinsuranceCurrencyByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaReinsuranceCurrency, error) {
	const q = `SELECT currency_no, reinsurance_ref, lien_flag, port_of_loading, approved_flag, gross_weight_kg
		FROM qnm.emea_reinsurance_currency WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCurrencyByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCurrency
	for rows.Next() {
		var r EmeaReinsuranceCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.ReinsuranceRef, &r.LienFlag, &r.PortOfLoading, &r.ApprovedFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCurrencyWithinLimit2 posts emea reinsurance currency when the surveyor report arrives.
func IsEmeaReinsuranceCurrencyWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceCurrencyByLienFlag returns every emea reinsurance currency matching the lien flag.
func (s *Store) FindEmeaReinsuranceCurrencyByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaReinsuranceCurrency, error) {
	const q = `SELECT currency_no, reinsurance_ref, lien_flag, port_of_loading, approved_flag, gross_weight_kg
		FROM qnm.emea_reinsurance_currency WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCurrencyByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCurrency
	for rows.Next() {
		var r EmeaReinsuranceCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.ReinsuranceRef, &r.LienFlag, &r.PortOfLoading, &r.ApprovedFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

