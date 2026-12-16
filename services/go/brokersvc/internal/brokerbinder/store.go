// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerbinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerBinderByBinderNo returns every broker binder matching the binder no.
func (s *Store) FindBrokerBinderByBinderNo(ctx context.Context, binderNo string) ([]BrokerBinder, error) {
	const q = `SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count
		FROM qnm.broker_binder WHERE binder_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerBinder
	for rows.Next() {
		var r BrokerBinder
		if err := rows.Scan(&r.BinderNo, &r.BrokerRef, &r.CurrencyCode, &r.ReserveAmount, &r.TaxAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerBinderWithinAppetite2 reverses broker binder after the broker amends the slip.
func IsBrokerBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindBrokerBinderByTaxAmount returns every broker binder matching the tax amount.
func (s *Store) FindBrokerBinderByTaxAmount(ctx context.Context, taxAmount float64) ([]BrokerBinder, error) {
	const q = `SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count
		FROM qnm.broker_binder WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBinderByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerBinder
	for rows.Next() {
		var r BrokerBinder
		if err := rows.Scan(&r.BinderNo, &r.BrokerRef, &r.CurrencyCode, &r.ReserveAmount, &r.TaxAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerBinderByBrokerRef returns every broker binder matching the broker ref.
func (s *Store) FindBrokerBinderByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerBinder, error) {
	const q = `SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count
		FROM qnm.broker_binder WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBinderByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerBinder
	for rows.Next() {
		var r BrokerBinder
		if err := rows.Scan(&r.BinderNo, &r.BrokerRef, &r.CurrencyCode, &r.ReserveAmount, &r.TaxAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerBinderByReserveAmount returns every broker binder matching the reserve amount.
func (s *Store) FindBrokerBinderByReserveAmount(ctx context.Context, reserveAmount float64) ([]BrokerBinder, error) {
	const q = `SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count
		FROM qnm.broker_binder WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBinderByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerBinder
	for rows.Next() {
		var r BrokerBinder
		if err := rows.Scan(&r.BinderNo, &r.BrokerRef, &r.CurrencyCode, &r.ReserveAmount, &r.TaxAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerBinderByVesselName returns every broker binder matching the vessel name.
func (s *Store) FindBrokerBinderByVesselName(ctx context.Context, vesselName string) ([]BrokerBinder, error) {
	const q = `SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count
		FROM qnm.broker_binder WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBinderByVesselName: %w", err)
	}
	defer rows.Close()
	var out []BrokerBinder
	for rows.Next() {
		var r BrokerBinder
		if err := rows.Scan(&r.BinderNo, &r.BrokerRef, &r.CurrencyCode, &r.ReserveAmount, &r.TaxAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerBinderByReserveAmount2 returns every broker binder matching the reserve amount.
func (s *Store) FindBrokerBinderByReserveAmount2(ctx context.Context, reserveAmount float64) ([]BrokerBinder, error) {
	const q = `SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count
		FROM qnm.broker_binder WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBinderByReserveAmount2: %w", err)
	}
	defer rows.Close()
	var out []BrokerBinder
	for rows.Next() {
		var r BrokerBinder
		if err := rows.Scan(&r.BinderNo, &r.BrokerRef, &r.CurrencyCode, &r.ReserveAmount, &r.TaxAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerBinderByCurrencyCode returns every broker binder matching the currency code.
func (s *Store) FindBrokerBinderByCurrencyCode(ctx context.Context, currencyCode string) ([]BrokerBinder, error) {
	const q = `SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count
		FROM qnm.broker_binder WHERE currency_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBinderByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerBinder
	for rows.Next() {
		var r BrokerBinder
		if err := rows.Scan(&r.BinderNo, &r.BrokerRef, &r.CurrencyCode, &r.ReserveAmount, &r.TaxAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerBinderByBinderNo2 returns every broker binder matching the binder no.
func (s *Store) FindBrokerBinderByBinderNo2(ctx context.Context, binderNo string) ([]BrokerBinder, error) {
	const q = `SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count
		FROM qnm.broker_binder WHERE binder_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBinderByBinderNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerBinder
	for rows.Next() {
		var r BrokerBinder
		if err := rows.Scan(&r.BinderNo, &r.BrokerRef, &r.CurrencyCode, &r.ReserveAmount, &r.TaxAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

