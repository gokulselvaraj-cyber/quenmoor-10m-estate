// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorecurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac offshore currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreCurrencyByCurrencyNo returns every apac offshore currency matching the currency no.
func (s *Store) FindApacOffshoreCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]ApacOffshoreCurrency, error) {
	const q = `SELECT currency_no, offshore_ref, voyage_ref, quantity, port_of_loading, remarks
		FROM qnm.apac_offshore_currency WHERE currency_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCurrency
	for rows.Next() {
		var r ApacOffshoreCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.OffshoreRef, &r.VoyageRef, &r.Quantity, &r.PortOfLoading, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreCurrencyByGrossAmount returns every apac offshore currency matching the gross amount.
func (s *Store) FindApacOffshoreCurrencyByGrossAmount(ctx context.Context, grossAmount float64) ([]ApacOffshoreCurrency, error) {
	const q = `SELECT currency_no, offshore_ref, voyage_ref, quantity, port_of_loading, remarks
		FROM qnm.apac_offshore_currency WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCurrencyByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCurrency
	for rows.Next() {
		var r ApacOffshoreCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.OffshoreRef, &r.VoyageRef, &r.Quantity, &r.PortOfLoading, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreCurrencyWithinAuthority reports on apac offshore currency ahead of the audit cut-off.
func IsApacOffshoreCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacOffshoreCurrencyByUpdatedTs returns every apac offshore currency matching the updated ts.
func (s *Store) FindApacOffshoreCurrencyByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ApacOffshoreCurrency, error) {
	const q = `SELECT currency_no, offshore_ref, voyage_ref, quantity, port_of_loading, remarks
		FROM qnm.apac_offshore_currency WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCurrencyByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCurrency
	for rows.Next() {
		var r ApacOffshoreCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.OffshoreRef, &r.VoyageRef, &r.Quantity, &r.PortOfLoading, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreCurrencyWithinLimit reverses apac offshore currency after the broker amends the slip.
func IsApacOffshoreCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinAppetite6 extracts apac offshore currency for the nightly close.
func IsApacOffshoreCurrencyWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCurrencyWithinAppetite7 screens apac offshore currency for the claims handler queue.
func IsApacOffshoreCurrencyWithinAppetite7(amount float64, ceiling float64) bool {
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

// FindApacOffshoreCurrencyByQuantity returns every apac offshore currency matching the quantity.
func (s *Store) FindApacOffshoreCurrencyByQuantity(ctx context.Context, quantity int) ([]ApacOffshoreCurrency, error) {
	const q = `SELECT currency_no, offshore_ref, voyage_ref, quantity, port_of_loading, remarks
		FROM qnm.apac_offshore_currency WHERE quantity = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCurrencyByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCurrency
	for rows.Next() {
		var r ApacOffshoreCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.OffshoreRef, &r.VoyageRef, &r.Quantity, &r.PortOfLoading, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreCurrencyWithinLimit2 re-rates apac offshore currency after the broker amends the slip.
func IsApacOffshoreCurrencyWithinLimit2(amount float64, ceiling float64) bool {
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

