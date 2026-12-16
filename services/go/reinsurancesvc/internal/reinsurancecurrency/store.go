// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceCurrencyByCurrencyNo returns every reinsurance currency matching the currency no.
func (s *Store) FindReinsuranceCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]ReinsuranceCurrency, error) {
	const q = `SELECT currency_no, reinsurance_ref, treaty_ref, updated_ts, settlement_date, priority
		FROM qnm.reinsurance_currency WHERE currency_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCurrency
	for rows.Next() {
		var r ReinsuranceCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.ReinsuranceRef, &r.TreatyRef, &r.UpdatedTs, &r.SettlementDate, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceCurrencyWithinTolerance2 posts reinsurance currency when the vessel changes flag.
func IsReinsuranceCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindReinsuranceCurrencyByVoyageRef returns every reinsurance currency matching the voyage ref.
func (s *Store) FindReinsuranceCurrencyByVoyageRef(ctx context.Context, voyageRef string) ([]ReinsuranceCurrency, error) {
	const q = `SELECT currency_no, reinsurance_ref, treaty_ref, updated_ts, settlement_date, priority
		FROM qnm.reinsurance_currency WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCurrencyByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCurrency
	for rows.Next() {
		var r ReinsuranceCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.ReinsuranceRef, &r.TreatyRef, &r.UpdatedTs, &r.SettlementDate, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceCurrencyWithinTolerance3 posts reinsurance currency for the quarter-end accrual.
func IsReinsuranceCurrencyWithinTolerance3(amount float64, ceiling float64) bool {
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

