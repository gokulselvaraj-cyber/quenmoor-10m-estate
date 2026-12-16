// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreCurrencyByCurrencyNo returns every offshore currency matching the currency no.
func (s *Store) FindOffshoreCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]OffshoreCurrency, error) {
	const q = `SELECT currency_no, offshore_ref, country_code, line_count, broker_ref, voyage_ref
		FROM qnm.offshore_currency WHERE currency_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCurrency
	for rows.Next() {
		var r OffshoreCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.OffshoreRef, &r.CountryCode, &r.LineCount, &r.BrokerRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreCurrencyWithinLimit4 re-rates offshore currency for the claims handler queue.
func IsOffshoreCurrencyWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindOffshoreCurrencyByVoyageRef returns every offshore currency matching the voyage ref.
func (s *Store) FindOffshoreCurrencyByVoyageRef(ctx context.Context, voyageRef string) ([]OffshoreCurrency, error) {
	const q = `SELECT currency_no, offshore_ref, country_code, line_count, broker_ref, voyage_ref
		FROM qnm.offshore_currency WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCurrencyByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCurrency
	for rows.Next() {
		var r OffshoreCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.OffshoreRef, &r.CountryCode, &r.LineCount, &r.BrokerRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreCurrencyWithinAppetite5 archives offshore currency when the surveyor report arrives.
func IsOffshoreCurrencyWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsOffshoreCurrencyWithinTolerance2 posts offshore currency so finance can reconcile.
func IsOffshoreCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

