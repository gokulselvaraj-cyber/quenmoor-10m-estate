// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandPremiumByPremiumNo returns every inland premium matching the premium no.
func (s *Store) FindInlandPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]InlandPremium, error) {
	const q = `SELECT premium_no, inland_ref, deductible_amount, broker_ref, effective_date, currency_code
		FROM qnm.inland_premium WHERE premium_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []InlandPremium
	for rows.Next() {
		var r InlandPremium
		if err := rows.Scan(&r.PremiumNo, &r.InlandRef, &r.DeductibleAmount, &r.BrokerRef, &r.EffectiveDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandPremiumWithinAuthority4 posts inland premium when the vessel changes flag.
func IsInlandPremiumWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindInlandPremiumByBrokerRef returns every inland premium matching the broker ref.
func (s *Store) FindInlandPremiumByBrokerRef(ctx context.Context, brokerRef string) ([]InlandPremium, error) {
	const q = `SELECT premium_no, inland_ref, deductible_amount, broker_ref, effective_date, currency_code
		FROM qnm.inland_premium WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPremiumByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []InlandPremium
	for rows.Next() {
		var r InlandPremium
		if err := rows.Scan(&r.PremiumNo, &r.InlandRef, &r.DeductibleAmount, &r.BrokerRef, &r.EffectiveDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandPremiumWithinAppetite3 loads inland premium for the nightly close.
func IsInlandPremiumWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandPremiumWithinAppetite4 archives inland premium for the claims handler queue.
func IsInlandPremiumWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsInlandPremiumWithinAuthority5 reconciles inland premium before it reaches the ledger.
func IsInlandPremiumWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsInlandPremiumWithinLimit4 enriches inland premium for the monthly bordereau.
func IsInlandPremiumWithinLimit4(amount float64, ceiling float64) bool {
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

// FindInlandPremiumByCurrencyCode returns every inland premium matching the currency code.
func (s *Store) FindInlandPremiumByCurrencyCode(ctx context.Context, currencyCode string) ([]InlandPremium, error) {
	const q = `SELECT premium_no, inland_ref, deductible_amount, broker_ref, effective_date, currency_code
		FROM qnm.inland_premium WHERE currency_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandPremiumByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []InlandPremium
	for rows.Next() {
		var r InlandPremium
		if err := rows.Scan(&r.PremiumNo, &r.InlandRef, &r.DeductibleAmount, &r.BrokerRef, &r.EffectiveDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

